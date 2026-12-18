# /// script
# requires-python = ">=3.10"
# dependencies = ["pillow==13.0.0"]
# ///
import os
import sys
from functools import cache
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont

from angle_stats import summarize

INK, GREEN, MUTED, GRID = '#182f27', '#006a48', '#475e56', '#d9e1da'


@cache
def font(size, bold):
    path = Path(os.environ['WINDIR']) / 'Fonts' / ('msyhbd.ttc' if bold else 'msyh.ttc')
    return ImageFont.truetype(str(path), size)


def ratio(row, adjusted):
    return str(row['support']) if adjusted else f"{row['correct']}/{row['total']}"


def percent(value):
    return f"{value:.1f}".removesuffix('.0') + '%'


def chart(group, title, result, adjusted):
    metric = 'adjusted' if adjusted else 'rate'
    image = Image.new('RGB', (1240, 670), '#fafbf8')
    draw = ImageDraw.Draw(image)

    def text(x, y, value, size=14, color=INK, anchor='mm', bold=False):
        draw.text((x, y), value, font=font(size, bold), fill=color, anchor=anchor)

    def curve(key, x, step, count, label):
        text(x-34, 86, label, 18, anchor='lm', bold=True)
        rows = {r['lo']: r for r in group[key]}
        for tick in (0, 25, 50, 75, 100):
            y = 272 - tick*1.4
            text(x-10, y, f'{tick}%', 12, MUTED, 'rm')
            draw.line((x, y, x+step*count, y), GRID)
        previous = None
        for i in range(count):
            cx = x + step*(i+.5)
            text(cx, 293, f'{5*i}–{5*i+5}°', 12, MUTED)
            row = rows.get(i*5)
            if not row:
                text(cx, 316, '—', color=MUTED)
                previous = None
                continue
            if row[metric] is None:
                text(cx, 311, '无对照', 12, MUTED)
                previous = None
                continue
            cy = 272 - row[metric]*1.4
            if previous:
                draw.line((previous, (cx, cy)), GREEN, 3)
            previous = (cx, cy)
            draw.ellipse((cx-4, cy-4, cx+4, cy+4), GREEN)
            text(cx, cy-15, percent(row[metric]), 13, GREEN, bold=True)
            if not adjusted:
                text(cx, 311, str(row['correct']), 12, GREEN)
            text(cx, 327, str(row['support'] if adjusted else row['total']), 12, MUTED)
        if not adjusted:
            text(x-10, 311, '正确', 12, GREEN, 'rm')
        text(x-10, 327, '样本', 12, MUTED, 'rm')

    correct = sum(r['correct'] for r in group['pose'])
    total = sum(r['total'] for r in group['pose'])
    text(24, 33, f'{title}识别率', 25, anchor='lm', bold=True)
    summary = f'{correct/total:.1%}   {correct}/{total}' if total else '无数据'
    if not adjusted:
        text(315, 33, summary, 21, GREEN, 'lm', True)
    legend = '可比样本数' if adjusted else '正确数 / 样本数'
    text(1210, 33, f"{result['rounds']} 轮    {legend}     — 无数据    缺失记录 {result['missing']}", 15, MUTED, 'rm')
    draw.line((24, 60, 1216, 60), GRID)
    curve('pose', 60, 44, 18, '摆放角')
    curve('view', 922, 49, 6, '拍摄角')
    text(24, 355, '拍摄角 ↓   ×   摆放角 →', 18, anchor='lm', bold=True)
    if len(result['sampling']) > 1 and 'stratified' in result['sampling']:
        ids = [int(i) for i in result['sampling']['stratified']]
        text(310, 355, '分层采样轮次 ' + ', '.join(map(str, sorted(ids))), 14, MUTED, 'lm')
    text(1210, 355, '每组 5°，含下限，末组含上限', 14, MUTED, 'rm')
    joint = {(r['lo'], r['viewLo']): r for r in group['joint']}
    for i in range(18):
        text(112+i*63, 385, f'{i*5}–{i*5+5}°', 13, MUTED)
    for j in range(6):
        y = 421 + j*44
        text(71, y, f'{j*5}–{j*5+5}°', 13, MUTED, 'rm')
        for i in range(18):
            x = 112 + i*63
            row = joint.get((i*5, j*5))
            box = (x-30, y-21, x+30, y+20)
            if row and row[metric] is not None:
                t = row[metric]/100
                fill = tuple(round(a+(b-a)*t) for a,b in zip((255,232,185), (0,88,60)))
                draw.rectangle(box, fill)
                color = 'white' if t >= .59 else '#071911'
                text(x, y-9, percent(row[metric]), 14, color, bold=True)
                sample = ratio(row, adjusted)
                text(x, y+9, sample, 11 if len(sample) >= 8 else 12, color)
            elif row:
                draw.rectangle(box, '#eee9df')
                text(x,y,'无对照',12,'#705437')
            else:
                draw.rectangle(box, '#edf0eb')
                text(x, y, '—', 13, '#89978f')
    return image


AXES = [('energy', '模拟灯能量 · 对数分组'), ('view', '拍摄角 · 天顶角 °'),
        ('distance', '拍摄距离 · 镜头到盘中心 mm'), ('pose', '二维码倾角 · 码面法线相对托盘法线 °'),
        ('height', '二维码高度 · 码心离槽底 mm'), ('incidence', '码面法线相对镜头方向夹角 °')]


def factors(group, title, result, missing, adjusted):
    metric = 'adjusted' if adjusted else 'rate'
    width = 1240
    sections = [(label, sorted(group[key], key=lambda r:r['lo']), missing[key]) for key, label in AXES]
    # Only sampled intervals are drawn. Keep enough space for each interval's exact counts.
    per_line = 24
    rows = sum(max(1, (len(data)+per_line-1)//per_line) for _, data, _ in sections)
    image = Image.new('RGB', (width, 64+rows*174), '#fafbf8')
    draw = ImageDraw.Draw(image)

    def label(x, y, value, size=14, color=INK, anchor='mm', bold=False):
        draw.text((x,y), value, font=font(size,bold), fill=color, anchor=anchor)

    label(26, 31, title+'识别率', 24, anchor='lm', bold=True)
    legend = '可比样本数' if adjusted else '正确数 / 样本数'
    label(width-25, 31, f"{result['rounds']} 轮    {legend}    仅显示有样本的区间    虚线区隔无数据段", 15, MUTED, 'rm')
    y = 64
    for caption, data, absent in sections:
        for start in range(0, max(len(data),1), per_line):
            bins = data[start:start+per_line]
            draw.line((24,y,width-24,y), GRID)
            label(24, y+21, caption, 17, anchor='lm', bold=True)
            if absent:
                label(width-25,y+21,f'缺少测量值 {absent}',14,MUTED,'rm')
            if not bins:
                label(width/2, y+88, '无数据', 16, MUTED)
            else:
                step = (width-88)/len(bins)
                for pct in (0,50,100):
                    yy = y+119-pct*.61
                    label(55,yy,f'{pct}%',12,MUTED,'rm')
                    draw.line((62,yy,width-26,yy),GRID)
                prev = None
                for i, row in enumerate(bins):
                    x = 62+(i+.5)*step
                    size = 11 if step < 62 else 13
                    label(x,y+137,f"{row['lo']:g}–{row['hi']:g}",size,MUTED)
                    if row[metric] is None:
                        label(x,y+157,'无对照',size,'#705437')
                        prev = None
                        continue
                    cy = y+119-row[metric]*.61
                    if prev:
                        if bins[i-1]['hi'] == row['lo']:
                            draw.line((prev,(x,cy)),GREEN,3)
                        else:
                            for top in range(y+37,y+161,8):
                                draw.line((x-step/2,top,x-step/2,top+3),'#9c8664')
                    prev = (x,cy)
                    draw.ellipse((x-4,cy-4,x+4,cy+4),GREEN)
                    label(x,cy-14,percent(row[metric]),size+1,GREEN,bold=True)
                    label(x,y+157,ratio(row, adjusted),size)
            y += 174
    return image


GROUPS = [('sensor','传感器','angles'), ('gateway','采集器','angles-gateway'), ('all','全部设备','angles-all')]


def render(batch, output):
    result = summarize(batch, output)
    for key, title, name in GROUPS:
        for adjusted, suffix, label in [(True, '-adjusted', '调整后'), (False, '', '原始')]:
            filename = name + suffix + '.png'
            chart(result[key], title+label, result, adjusted).save(output / filename)
            factors(result[key], title+label, result, result['missingByAxis'][key], adjusted).save(
                output / filename.replace('angles', 'curves'))
    return result


def window(batch, output):
    import ctypes
    import tkinter as tk
    from tkinter import messagebox
    ctypes.windll.user32.SetProcessDPIAware()
    root = tk.Tk()
    root.title('识别率 · ' + batch.name)
    root.configure(bg='#fafbf8')
    bar = tk.Frame(root, bg='#fafbf8')
    bar.pack(fill='x', padx=18, pady=6)
    plot = tk.Canvas(root, width=1240, height=min(root.winfo_screenheight()-200, 900), highlightthickness=0, bg='#fafbf8')
    scroll = tk.Scrollbar(root, command=plot.yview)
    scroll.pack(side='right',fill='y')
    plot.configure(yscrollcommand=scroll.set)
    plot.pack(fill='both',expand=True)
    picture = plot.create_image(0,0,anchor='nw')
    root.bind('<MouseWheel>', lambda e: plot.yview_scroll(-int(e.delta/120),'units'))
    mode = tk.StringVar(value='curves')
    selected = tk.StringVar(value='angles')
    suffix = tk.StringVar(value='-adjusted')

    def display():
        plot.image = tk.PhotoImage(file=str(output / (selected.get().replace('angles', mode.get())+suffix.get()+'.png')))
        plot.itemconfigure(picture,image=plot.image)
        plot.configure(scrollregion=plot.bbox('all'))

    for _, label, name in GROUPS:
        tk.Radiobutton(bar, text=label, value=name, variable=selected, command=display,
                       font=('Microsoft YaHei UI', 10), indicatoron=False, relief='flat', padx=16,
                       bg='#fafbf8', fg=INK, selectcolor='#cce8d8').pack(side='left')
    for label, value in [('调整后','-adjusted'),('原始','')]:
        tk.Radiobutton(bar, text=label, value=value, variable=suffix, command=display,
                       font=('Microsoft YaHei UI', 10), indicatoron=False, relief='flat', padx=16,
                       bg='#fafbf8', fg=INK, selectcolor='#cce8d8').pack(side='left')
    for name, value in [('统计曲线','curves'),('角度热图','angles')]:
        tk.Radiobutton(bar, text=name, value=value, variable=mode, command=display,
                       font=('Microsoft YaHei UI', 10), indicatoron=False, relief='flat', padx=16,
                       bg='#fafbf8', fg=INK, selectcolor='#cce8d8').pack(side='right')
    tk.Button(bar, text='打开目录', command=lambda: os.startfile(output), bg='#fafbf8',
              fg=GREEN, relief='flat', font=('Microsoft YaHei UI', 10)).pack(side='right')
    previous = None

    def refresh():
        nonlocal previous
        version = {p for pattern in ('*/report.json','*/stats.json','report.json')
                   for p in batch.glob(pattern)}
        if previous != version:
            try:
                render(batch, output)
                display()
            except (OSError, ValueError) as error:
                messagebox.showerror('角度统计', str(error))
                return
            previous = version
        root.after(5000, refresh)

    refresh()
    root.mainloop()


if __name__ == '__main__':
    folder = Path(sys.argv[1])
    window(folder, Path(sys.argv[2]) if len(sys.argv)>2 else folder)
