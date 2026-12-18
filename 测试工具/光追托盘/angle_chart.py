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


def ratio(row):
    return f"{row['correct']}/{row['total']}"


def percent(row):
    return f"{row['rate']:.1f}".removesuffix('.0') + '%'


def chart(group, title, batch, result):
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
            cy = 272 - row['rate']*1.4
            if previous:
                draw.line((previous, (cx, cy)), GREEN, 3)
            previous = (cx, cy)
            draw.ellipse((cx-4, cy-4, cx+4, cy+4), GREEN)
            text(cx, cy-15, percent(row), 13, GREEN, bold=True)
            text(cx, 311, str(row['correct']), 12, GREEN)
            text(cx, 327, str(row['total']), 12, MUTED)
        text(x-10, 311, '正确', 12, GREEN, 'rm')
        text(x-10, 327, '样本', 12, MUTED, 'rm')

    correct = sum(r['correct'] for r in group['pose'])
    total = sum(r['total'] for r in group['pose'])
    text(24, 33, f'{title}识别率', 25, anchor='lm', bold=True)
    summary = f'{correct/total:.1%}   {correct}/{total}' if total else '无数据'
    text(255, 33, summary, 21, GREEN, 'lm', True)
    text(1210, 33, '{0} 轮    正确数 / 样本数     — 无数据    缺失记录 {1}'.format(result['rounds'],result['missing']), 15, MUTED, 'rm')
    draw.line((24, 60, 1216, 60), GRID)
    curve('pose', 60, 44, 18, '摆放角')
    curve('view', 922, 49, 6, '拍摄角')
    text(24, 355, '拍摄角 ↓   ×   摆放角 →', 18, anchor='lm', bold=True)
    if len(result['sampling']) > 1:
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
            if row:
                t = row['rate']/100
                fill = tuple(round(a+(b-a)*t) for a,b in zip((255,232,185), (0,88,60)))
                draw.rectangle(box, fill)
                color = 'white' if t >= .59 else '#071911'
                text(x, y-9, percent(row), 14, color, bold=True)
                text(x, y+9, ratio(row), 11 if len(ratio(row)) >= 8 else 12, color)
            else:
                draw.rectangle(box, '#edf0eb')
                text(x, y, '—', 13, '#89978f')
    return image


GROUPS = [('sensor','传感器','angles'), ('gateway','采集器','angles-gateway'), ('all','全部设备','angles-all')]


def render(batch, output):
    result = summarize(batch, output)
    for key, title, name in GROUPS:
        image = chart(result[key], title, batch, result)
        image.save(output / f'{name}.png')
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
    plot = tk.Label(root, bg='#fafbf8', relief='flat')
    plot.pack()
    selected = tk.StringVar(value='angles')

    def display():
        plot.image = tk.PhotoImage(file=str(output / (selected.get()+'.png')))
        plot.configure(image=plot.image)

    for _, label, name in GROUPS:
        tk.Radiobutton(bar, text=label, value=name, variable=selected, command=display,
                       font=('Microsoft YaHei UI', 10), indicatoron=False, relief='flat', padx=16,
                       bg='#fafbf8', fg=INK, selectcolor='#cce8d8').pack(side='left')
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
