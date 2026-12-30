import ctypes as ct
import json
import os
import random
import subprocess
import sys
import tkinter as tk
from datetime import datetime
from pathlib import Path
from queue import SimpleQueue
from threading import Thread
from time import monotonic
from tkinter import filedialog, messagebox, ttk

from angle_stats import compact_round

HERE = Path(__file__).resolve().parent
PARALLEL = 10
STAGES = dict(start='启动', prepare='制码', drop='摆放', done='汇总', complete='完成', failed='失败')
PAPER, INK, GREEN = '#fafaf7', '#202c27', '#146449'


def bind_process_tree():
    # Windows x64 JobObjectExtendedLimitInformation, KILL_ON_JOB_CLOSE.
    kernel = ct.WinDLL('kernel32', use_last_error=True)
    kernel.CreateJobObjectW.restype = ct.c_void_p
    job = ct.c_void_p(kernel.CreateJobObjectW(None, None))
    limits = (ct.c_uint32 * 36)()
    limits[4] = 0x2000
    if not (job and kernel.SetInformationJobObject(job, 9, limits, ct.sizeof(limits))
            and kernel.AssignProcessToJobObject(job, ct.c_void_p(-1))):
        raise ct.WinError(ct.get_last_error())


def progress(row, frame, done):
    total = row.get('frames')
    if not total or row['stage'] == 'failed':
        return '–'
    current = row.get(frame)
    if current:
        return f'第 {current}/{total} 帧'
    count = row.get(done, 0)
    return '完成' if count == total else f'已完成 {count}/{total}'


def status(row):
    stage = row['stage']
    if row.get('render_failed'):
        return '渲染失败' if row.get('gpu') else '5060 未启动'
    if stage in STAGES:
        return STAGES[stage] + ' ' + row.get('detail', '')
    gpu = row.get('gpu', '')
    return gpu.replace('NVIDIA GeForce ', '').replace(' Laptop GPU', '') or '等待'


def run_round(batch, index, seed, batch_seed, events):
    directory = batch / index
    command = ['uv', 'run', 'run.py', directory, '--seed', str(seed), '--frames', '3',
               '--face', 'front' if int(index)%2 else 'back', '--samples', '4', '--threads', '1', '--sampling', 'stratified',
               '--batch-seed', str(batch_seed), '--round-index', str(int(index)-1)]
    log = batch / f'{index}.log'
    try:
        with log.open('wb') as output, subprocess.Popen(
                command, cwd=HERE, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                creationflags=subprocess.CREATE_NO_WINDOW,
                env=dict(os.environ, PYTHONIOENCODING='utf-8', OMP_NUM_THREADS='1',
                         OPENBLAS_NUM_THREADS='1', MKL_NUM_THREADS='1')) as process:
            failure = ''
            for line in process.stdout:
                output.write(line)
                if line.startswith(b'EVENT '):
                    output.flush()
                    event = json.loads(line[6:])
                    if event['stage'] == 'failed':
                        failure = event['detail']
                    else:
                        events.put((index, event))
            code = process.wait()
        if code or failure:
            events.put((index, dict(stage='failed', detail=failure or f'退出码 {code}',
                                    render_failed=failure.startswith('Blender exit'))))
            return
        report = json.loads((directory / 'report.json').read_text('utf8'))
        events.put((index, dict(stage='complete', totals=report['totals'], meanMs=report['meanMs'],
                                detail=f"{report['located']}/{len(report['frames'])} 定位")))
    except (OSError, ValueError, KeyError) as error:
        events.put((index, dict(stage='failed', detail=str(error))))


class Preview:
    def __init__(self, parent, column, stream, title):
        self.stream = stream
        self.title = title
        self.label = tk.Label(parent, bg=PAPER, fg=INK, font=('Microsoft YaHei UI', 10))
        self.label.grid(row=0, column=column, pady=10)
        self.canvas = tk.Canvas(parent, bg='#eef0eb', width=240, height=320, highlightthickness=0)
        self.canvas.grid(row=1, column=column, padx=4)
        self.picture = self.canvas.create_image(120, 160)
        self.path = None

    def show(self, index, row):
        key = self.stream
        current = row.get(key + 'Frame') or row.get('scanned' if key == 'scan' else 'rendered')
        preview = row.get(key + 'PreviewFrame')
        path = row.get(key + 'Preview') if preview == current else None
        if path != self.path:
            self.image = tk.PhotoImage(file=path) if path else None
            self.canvas.itemconfigure(self.picture, image=self.image or '')
            self.path = path
        text = self.title if index else ''
        if index and key == 'render':
            text = f'第{int(index)}轮 · {text}'
            if path and path.endswith('-low.png'):
                text += '预览'
        if current:
            text += f'  {current}/{row["frames"]}'
        if path and key == 'scan':
            text += f'  ·  {row["scanHits"]} 码'
        self.label.configure(text=text)


def statistics(batch=None):
    if not batch:
        batch = filedialog.askdirectory(title='选择测试批次', initialdir=HERE / '测试结果')
    if batch:
        return subprocess.Popen(['uv', 'run', HERE / 'angle_chart.py', batch], cwd=HERE,
                                creationflags=subprocess.CREATE_NO_WINDOW)


class Dashboard:
    def __init__(self, root):
        self.root = root
        root.title('光追托盘')
        root.configure(bg=PAPER)
        root.option_add('*Font', ('Microsoft YaHei UI', 11))
        side = tk.Frame(root, bg='#e8eee6', padx=24, pady=28)
        side.pack(side='left', fill='y')
        tk.Label(side, text='随机轮数', bg=side['bg'], fg=INK).pack(anchor='w')
        self.count = tk.Entry(side, width=9, relief='flat', font=('Segoe UI', 18), fg=INK)
        self.count.insert(0, str(PARALLEL))
        self.count.pack(fill='x', ipady=4, pady=(8, 18))
        self.start = tk.Button(side, text='开始测试', command=self.begin, relief='flat',
                               bg=GREEN, fg='white', activebackground=INK, activeforeground='white',
                               disabledforeground='#c8dfd6', pady=8)
        self.start.pack(fill='x')
        self.progress = tk.Label(side, bg=side['bg'], fg=INK)
        self.progress.pack(pady=16)
        self.open = tk.Button(side, text='查看结果', command=lambda: os.startfile(self.batch),
                              state='disabled', relief='flat', bg=PAPER, fg=GREEN, pady=6)
        self.open.pack(side='bottom', fill='x')
        tk.Button(side, text='历史统计', command=statistics, relief='flat', bg=PAPER,
                  fg=GREEN, pady=6).pack(side='bottom', fill='x', pady=10)
        area = tk.Frame(root, bg=PAPER)
        area.pack(fill='both', expand=True, padx=12, pady=(6, 0))
        canvas = tk.Canvas(area, bg=PAPER, width=1032, height=396, highlightthickness=0)
        scrollbar = ttk.Scrollbar(area, command=canvas.yview)
        scrollbar.pack(side='right', fill='y')
        canvas.pack(side='left', fill='both', expand=True)
        canvas.configure(yscrollcommand=scrollbar.set, yscrollincrement=38)
        strip = tk.Frame(canvas, bg=PAPER)
        canvas.create_window(0, 0, window=strip, anchor='nw')
        strip.bind('<Configure>', lambda e: canvas.configure(scrollregion=canvas.bbox('all')))
        self.canvas = canvas
        self.previews = []
        for slot in range(PARALLEL):
            pair = tk.Frame(strip, bg=PAPER)
            pair.grid(row=slot//2, column=slot%2, padx=10)
            self.previews.append((Preview(pair, 0, 'render', '渲染'), Preview(pair, 1, 'scan', '扫码')))
        root.bind('<MouseWheel>', lambda e: canvas.yview_scroll(-int(e.delta/120)*3, 'units')
                  if str(e.widget).startswith(str(area)) else None)
        style = ttk.Style()
        style.theme_use('clam')
        style.configure('Treeview', font=('Microsoft YaHei UI', 10), background=PAPER,
                        fieldbackground=PAPER, foreground=INK, rowheight=46, borderwidth=0)
        style.configure('Treeview.Heading', background=PAPER, foreground='#526059',
                        font=('Microsoft YaHei UI', 10), relief='flat', padding=(0, 10))
        style.map('Treeview', background=[('selected', '#dcece0')], foreground=[('selected', INK)])
        columns = {'轮次':66, '状态':206, 'GPU 渲染':120, 'CPU 识别':120,
                   '用时':82, '正确':62, '漏读':62, '错槽':62,
                   '错码':62, '多码':62, '识别 ms':90}
        table = self.table = ttk.Treeview(root, columns=list(columns), show='headings', height=4)
        for name, width in columns.items():
            table.heading(name, text=name)
            table.column(name, width=width, anchor='center')
        table.tag_configure('failed', foreground='#ad3628')
        table.tag_configure('complete', foreground=GREEN)
        scroll = ttk.Scrollbar(root, command=table.yview)
        table.configure(yscrollcommand=scroll.set)
        scroll.pack(side='right', fill='y')
        table.pack(fill='both', expand=True, padx=12, pady=14)
        table.bind('<Double-1>', self.inspect)
        root.update_idletasks()
        root.minsize(root.winfo_reqwidth(), root.winfo_reqheight())
        self.active = {}
        self.events = SimpleQueue()
        root.protocol('WM_DELETE_WINDOW', self.close)

    def close(self):
        if not self.active or messagebox.askyesno('光追托盘', '结束所有测试并退出？'):
            self.root.destroy()

    def inspect(self, event):
        index = self.table.identify_row(event.y)
        if index:
            directory = self.batch / index
            log = self.batch / f'{index}.log'
            target = directory
            tags = self.table.item(index, 'tags')
            if 'failed' in tags:
                render_log = directory / 'render.log'
                target = render_log if 'render_failed' in tags and render_log.exists() else log
            os.startfile(target if target.exists() else self.batch)

    def begin(self):
        value = self.count.get().strip()
        if not value.isdecimal() or int(value) < 1:
            self.count.select_range(0, 'end')
            self.count.focus_set()
            self.count.bell()
            return
        batch = HERE / '测试结果' / datetime.now().strftime('%Y%m%d-%H%M%S-%f')
        try:
            batch.mkdir(parents=True)
        except OSError as error:
            messagebox.showerror('光追托盘', str(error))
            return
        self.batch = batch
        self.batch_seed = random.randrange(2**31)
        self.canvas.yview_moveto(0)
        self.next_launch = 0
        self.total = int(value)
        self.launched = self.failed = 0
        self.start.configure(state='disabled')
        self.count.configure(state='disabled')
        self.open.configure(state='normal')
        self.table.delete(*self.table.get_children())
        for pair in self.previews:
            for preview in pair:
                preview.show(None, {})
        self.tick()

    def tick(self):
        while not self.events.empty():
            index, event = self.events.get()
            self.active[index].update(event)
        for index, row in list(self.active.items()):
            stage = row['stage']
            for preview in self.previews[row['slot']]:
                preview.show(index, row)
            elapsed = int(monotonic() - row['since'])
            totals = row.get('totals', {})
            ms = row.get('meanMs', row.get('ms'))
            values = [int(index), status(row), progress(row, 'renderFrame', 'rendered'),
                      progress(row, 'scanFrame', 'scanned'),
                      f'{elapsed//60:02}:{elapsed%60:02}',
                      *(totals.get(k, '–') for k in ('correct','miss','wrongSlot','wrongCode','multiple')),
                      f'{ms:.1f}' if ms is not None else '–']
            tags = (stage, 'render_failed') if row.get('render_failed') else (stage,)
            self.table.item(index, values=values, tags=tags)
            if stage in ('complete', 'failed'):
                if stage == 'complete':
                    try:
                        compact_round(self.batch / index)
                    except OSError as error:
                        messagebox.showerror('统计归档', str(error))
                self.failed += stage == 'failed'
                del self.active[index]
                self.table.move(index, '', 'end')
        workers = min(PARALLEL, self.total)
        if self.launched < self.total and len(self.active) < workers and monotonic() >= self.next_launch:
            self.next_launch = monotonic() + .85
            self.launched += 1
            index = f'{self.launched:04}'
            self.table.insert('', len(self.active), iid=index, values=(self.launched, '启动'))
            used = {row['slot'] for row in self.active.values()}
            slot = next(i for i in range(workers) if i not in used)
            self.active[index] = dict(stage='start', since=monotonic(), slot=slot)
            for preview in self.previews[slot]:
                preview.show(index, self.active[index])
            Thread(target=run_round, daemon=True, args=(self.batch, index, random.randrange(2**31),
                   self.batch_seed, self.events)).start()
        finished = self.launched - len(self.active)
        self.progress.configure(text=f'{finished} / {self.total}' + (f'  失败 {self.failed}' if self.failed else ''))
        if finished < self.total:
            self.root.after(50, self.tick)
        else:
            self.start.configure(state='normal')
            self.count.configure(state='normal')
            statistics(self.batch)


if __name__ == '__main__':
    ct.windll.user32.SetProcessDPIAware()
    root = tk.Tk()
    if '--stats' in sys.argv:
        root.withdraw()
        statistics(sys.argv[2] if len(sys.argv)>2 else None)
        root.destroy()
    else:
        bind_process_tree()
        Dashboard(root)
        root.mainloop()
