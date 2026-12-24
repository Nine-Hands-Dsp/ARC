"""Illustrations de la notice d'apres les captures de la vraie fenetre (tools/render) : python3 tools/notice_images.py <dossier des captures>"""
import os, sys, json
from PIL import Image, ImageDraw, ImageFont
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SH = sys.argv[1]; OUT = os.path.join(ROOT, 'tools', 'manual_assets')
L = json.load(open(os.path.join(ROOT, 'tools', 'layout.json')))
alpha = Image.open(os.path.join(ROOT, 'assets', 'background.png')).getchannel('A')
def cap(n):
    im = Image.open(os.path.join(SH, n + '.png')).convert('RGBA'); im.putalpha(alpha); return im
def crop(im, box_units, name, w=None):
    x0, y0, x1, y1 = [v * 2 for v in box_units]; c = im.crop((int(x0), int(y0), int(x1), int(y1)))
    if w and c.width > w: c = c.resize((w, round(c.height * w / c.width)), Image.LANCZOS)
    c.save(os.path.join(OUT, name)); print(name, c.size)
o, b = cap('arc_exact_orange'), cap('arc_exact_cyan')
# couverture minimale : pedale detouree (alpha du fond), reflet au sol, halo orange tres doux
import numpy as np
cut = o.resize((1400, round(1400 * 1800 / 2350)), Image.LANCZOS); cw, ch = cut.size; pad = int(cw * 0.16)
cv = Image.new('RGBA', (cw + 2 * pad, pad + int(ch * 1.30)), (0, 0, 0, 255))
yy, xx = np.mgrid[0:cv.height, 0:cv.width].astype(np.float32)
glow = np.exp(-(((xx - cv.width / 2) / (cw * 0.62)) ** 2 + ((yy - pad - ch * 0.45) / (ch * 0.48)) ** 2)) * 30
glow *= np.clip(np.minimum.reduce([xx, cv.width - 1 - xx, yy, cv.height - 1 - yy]) / (pad * 0.9), 0, 1) ** 2
cv = Image.alpha_composite(cv, Image.fromarray(np.dstack([glow, glow * 0.52, glow * 0.18, np.full_like(glow, 255)]).astype(np.uint8), 'RGBA'))
refl = np.array(cut.transpose(Image.FLIP_TOP_BOTTOM)).astype(np.float32)
refl[..., 3] *= (np.clip(1 - np.arange(ch) / (ch * 0.22), 0, 1) ** 1.6 * 0.22)[:, None]
cv.alpha_composite(Image.fromarray(refl.astype(np.uint8), 'RGBA'), (pad, pad + ch + 6)); cv.alpha_composite(cut, (pad, pad))
cv.crop((0, 0, cv.width, pad + int(ch * 1.20))).convert('RGB').save(os.path.join(OUT, 'cover_cutout.png'))
# distance de l'archet : trois etats cote a cote
ds = [cap(n).crop((406, 955, 1590, 1145)) for n in ('arc_dist_loin', 'arc_dist_normal', 'arc_dist_contact')]
w3 = Image.new('RGB', (1184 * 3 + 80, 190), 'white')
for i, q in enumerate(ds): w3.paste(q.convert('RGB'), (i * 1224, 0))
w3.resize((1816, round(190 * 1816 / w3.width)), Image.LANCZOS).save(os.path.join(OUT, 'distance.png'))
crop(o, (55, 70, 1120, 260), 'knobs_orange.png', 1600); crop(b, (55, 70, 1120, 260), 'knobs_blue.png', 1600)
crop(b, (80, 270, 920, 410), 'voice_selector.png', 1400)
crop(o, (120, 640, 1060, 845), 'footswitches.png', 1600)
crop(o, (280, 640, 900, 700), 'presets_leds.png', 1200)
for n, f in (('arc_play_status', 'status_string.png'), ('arc_play_larsen', 'larsen_display.png')):
    crop(cap(n), (195, 425, 980, 580), f, 1400)
for n, f in (('arc_play_status', 'status_cc.png'), ('arc_play_learn', 'status_learn.png'), ('arc_play_assigned', 'status_assigned.png'), ('arc_play_hold', 'status_hold.png')):
    crop(cap(n), (195, 425, 980, 474), f, 1400)
# vue annotee : numeros des sections 3
a = o.copy(); d = ImageDraw.Draw(a)
fnt = ImageFont.truetype(os.path.join(ROOT, 'assets', 'fonts', 'Poppins-Bold.ttf'), 34)
pts = [(k[0], 92) for k in L['knobs']] + [(L['modeBtn'][0] + 48, 355), (980, 355), (190, 450), (190, 525), (316, 642), (L['foots'][0][0] - 82, 740), (L['foots'][1][0] + 82, 740)]
for i, (x, y) in enumerate(pts):
    x, y = x * 2, y * 2; r = 26
    d.ellipse((x - r, y - r, x + r, y + r), fill=(232, 130, 46, 255), outline=(255, 255, 255, 255), width=3)
    d.text((x, y + 1), str(i + 1), font=fnt, fill='white', anchor='mm')
a.resize((1400, round(1400 * 1800 / 2350)), Image.LANCZOS).save(os.path.join(OUT, 'annotated.png'))
