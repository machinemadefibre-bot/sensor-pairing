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


def counts(row, adjusted):
    return (row['support'], row['supportRounds']) if adjusted else (row['correct'], row['total'])


def ratio(row, adjusted):
    return '{}/{}'.format(*counts(row, adjusted))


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
            first, second = counts(row, adjusted)
            text(cx, 311, str(first), 12, GREEN)
            text(cx, 327, str(second), 12, MUTED)
        text(x-10, 311, '可比数' if adjusted else '正确', 12, GREEN, 'rm')
        text(x-10, 327, '轮数' if adjusted else '样本', 12, MUTED, 'rm')

    correct = sum(r['correct'] for r in group['pose'])
    total = sum(r['total'] for r in group['pose'])
    text(24, 33, f'{title}识别率', 25, anchor='lm', bold=True)
    summary = f'{correct/total:.1%}   {correct}/{total}' if total else '无数据'
    if not adjusted:
        text(315, 33, summary, 21, GREEN, 'lm', True)
    legend = '可比观测数 / 轮数    无对照表示缺少共同支持    未估计置信区间' if adjusted else '正确数 / 样本数'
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
    legend = '可比观测数 / 轮数    无对照表示缺少共同支持    未估计置信区间' if adjusted else '正确数 / 样本数'
    label(width-25, 31, f"{result['rounds']} 轮    {legend}    虚线区隔无数据段", 15, MUTED, 'rm')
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


def difference(value):
    return f'{value:+.1f}' if abs(value) >= .05 else '0.0'


def adjusted_image(group, title, result, joint=False):
    sections = [(label, sorted(group[key], key=lambda r:r['lo'])) for key, label in AXES]
    per_line = 18
    lines = sum(max(1,(len(data)+per_line-1)//per_line) for _,data in sections)
    image = Image.new('RGB', (1240, 752 if joint else 76+lines*298), '#fafbf8')
    draw = ImageDraw.Draw(image)

    def text(x,y,value,size=13,color=INK,anchor='mm',bold=False):
        draw.text((x,y),value,font=font(size,bold),fill=color,anchor=anchor)

    text(22,26,title+'识别率差 · 百分点',22,anchor='lm',bold=True)
    text(1215,25,f"{result['rounds']} 轮    无对照表示缺少共同支持    标准误按轮估计，— 表示无法估计",14,MUTED,'rm')
    if joint:
        text(22,57,'拍摄角 ↓   ×   摆放角 →     对照为同层平均值',16,anchor='lm',bold=True)
        text(1215,57,'每格依次为差值、目标与对照率、目标观测数与轮数、标准误',14,MUTED,'rm')
        cells = {(r['lo'],r['viewLo']):r for r in group['joint']}
        for i in range(18):
            text(110+i*63,91,f'{i*5}–{i*5+5}°',13)
        for j in range(6):
            y = 158+j*106
            text(72,y,f'{j*5}–{j*5+5}°',13,MUTED,'rm')
            for i in range(18):
                x = 110+i*63
                r = cells.get((i*5,j*5))
                box = (x-30,y-51,x+30,y+51)
                if not r or r['delta'] is None:
                    draw.rectangle(box,'#eee9df' if r else '#edf0eb')
                    text(x,y,'无对照' if r else '无数据',12,MUTED)
                    continue
                delta = r['delta']
                t = abs(delta)/100
                end = (0,90,60) if delta >= 0 else (160,57,15)
                fill = tuple(round(245+(v-245)*t) for v in end)
                draw.rectangle(box,fill)
                c = INK if t < .63 else 'white'
                text(x,y-38,difference(delta),14,c,bold=True)
                text(x,y-18,percent(r['adjusted']),12,c)
                text(x,y,percent(r['referenceRate']),12,c)
                text(x,y+18,ratio(r, True),12,c)
                text(x,y+38,'—' if r['se'] is None else f"{r['se']:.1f}",12,c)
        return image

    text(22,55,'目标率 − 同权参考率     数量为匹配后的槽位观测数 / 轮数     各档的可比样本可能不同',14,MUTED,'lm')
    y = 76
    for caption,data in sections:
        for start in range(0,max(len(data),1),per_line):
            bins = data[start:start+per_line]
            draw.line((22,y,1218,y),GRID)
            text(24,y+21,caption,17,anchor='lm',bold=True)
            if not bins:
                text(620,y+140,'无数据',16,MUTED)
                y += 298
                continue
            lo,hi = bins[0]['referenceLo'], bins[0]['referenceHi']
            if lo is not None:
                text(1214,y+21,f'参考档 {lo:g}–{hi:g}',15,MUTED,'rm')
            for tick in (-100,0,100):
                yy = y+97-tick*.45
                text(84,yy,str(tick),12,MUTED,'rm')
                draw.line((96,yy,1216,yy),GRID if tick else '#afbeb5')
            for j,heading in enumerate(('区间','目标率','参考率','目标数量','参考数量','差值标准误')):
                text(84,y+164+j*23,heading,13,MUTED,'rm')
            prev = None
            for i,r in enumerate(bins):
                x = 96+(i+.5)*1120/len(bins)
                text(x,y+164,f"{r['lo']:g}–{r['hi']:g}",13,bold=True)
                if r['delta'] is None:
                    text(x,y+187,'无对照',13,'#785134')
                    prev = None
                    continue
                cy = y+97-r['delta']*.45
                if prev and bins[i-1]['hi']==r['lo']:
                    draw.line((prev,(x,cy)),GREEN,2)
                prev = (x,cy)
                draw.ellipse((x-4,cy-4,x+4,cy+4),GREEN)
                text(x,cy-14,difference(r['delta']),14,GREEN,bold=True)
                text(x,y+187,percent(r['adjusted']),13,GREEN)
                text(x,y+210,percent(r['referenceRate']))
                text(x,y+233,ratio(r,True),12)
                text(x,y+256,f"{r['referenceSupport']}/{r['referenceRounds']}",12)
                text(x,y+279,'—' if r['se'] is None else f"{r['se']:.1f}",13,MUTED)
            y += 298
    return image


GROUPS = [('sensor','传感器','angles'), ('gateway','采集器','angles-gateway'), ('all','全部设备','angles-all')]


def render(batch, output):
    result = summarize(batch, output)
    for key, title, name in GROUPS:
        raw = title+'原始'
        chart(result[key], raw, result, False).save(output / (name+'.png'))
        curves = name.replace('angles','curves')
        factors(result[key],raw,result,result['missingByAxis'][key],False).save(output / (curves+'.png'))
        adjusted_image(result[key],title,result,True).save(output / (name+'-adjusted.png'))
        adjusted_image(result[key],title,result).save(output / (curves+'-adjusted.png'))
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
