#!/usr/bin/env python3
"""Draws every bitmap of the game screen into TouchGFX/assets/images (standard library only).

usage: python tools/make_sprites.py [--preview out.png]

The projection below must match TouchGFX/gui/include/gui/screen1_screen/Projection.hpp.
"""
import math
import os
import struct
import sys
import zlib

W, H, HORIZON = 240, 320, 96
NEAR_Y = 270                      # screen row of an object that reaches the car
CENTER = 120


def half_width(y):
    return 12 + (y - HORIZON) * 100 / 224


def depth_of(y):
    """Inverse of screen_y(): road distance shown at screen row y."""
    t = (-0.3 + math.sqrt(max(0.0, 0.09 + 2.8 * (y - 100) / 170))) / 1.4
    return 240 * t


def screen_y(depth):
    t = depth / 240
    return 100 + 170 * (0.3 * t + 0.7 * t * t)


# ---------------------------------------------------------------- canvas
CLEAR = (0, 0, 0, 0)


class Canvas:
    def __init__(self, w, h, fill=CLEAR):
        self.w, self.h = w, h
        self.p = [[fill] * w for _ in range(h)]

    def put(self, x, y, c):
        if 0 <= x < self.w and 0 <= y < self.h:
            self.p[y][x] = c

    def rect(self, x, y, w, h, c):
        for j in range(y, y + h):
            for i in range(x, x + w):
                self.put(i, j, c)

    def box(self, x, y, w, h, fill, line):
        self.rect(x, y, w, h, line)
        self.rect(x + 1, y + 1, w - 2, h - 2, fill)

    def poly(self, pts, c, line=None):
        for y in range(self.h):
            xs = []
            for (x0, y0), (x1, y1) in zip(pts, pts[1:] + pts[:1]):
                if (y0 <= y + 0.5 < y1) or (y1 <= y + 0.5 < y0):
                    xs.append(x0 + (y + 0.5 - y0) * (x1 - x0) / (y1 - y0))
            xs.sort()
            for a, b in zip(xs[::2], xs[1::2]):
                for x in range(int(math.ceil(a - 0.5)), int(math.floor(b - 0.5)) + 1):
                    self.put(x, y, c)
        if line:
            for (x0, y0), (x1, y1) in zip(pts, pts[1:] + pts[:1]):
                n = int(max(abs(x1 - x0), abs(y1 - y0))) or 1
                for i in range(n + 1):
                    self.put(int(x0 + (x1 - x0) * i / n), int(y0 + (y1 - y0) * i / n), line)

    def ellipse(self, cx, cy, rx, ry, c):
        for y in range(self.h):
            for x in range(self.w):
                if ((x + 0.5 - cx) / rx) ** 2 + ((y + 0.5 - cy) / ry) ** 2 <= 1:
                    self.put(x, y, c)

    def scaled(self, s):
        w, h = max(1, round(self.w * s)), max(1, round(self.h * s))
        out = Canvas(w, h)
        for y in range(h):
            for x in range(w):
                out.p[y][x] = self.p[min(self.h - 1, int((y + 0.5) * self.h / h))][min(self.w - 1, int((x + 0.5) * self.w / w))]
        return out

    def paste(self, other, x, y):
        for j in range(other.h):
            for i in range(other.w):
                r, g, b, a = other.p[j][i]
                if a and 0 <= x + i < self.w and 0 <= y + j < self.h:
                    br, bg, bb, _ = self.p[y + j][x + i]
                    self.p[y + j][x + i] = tuple((c * a + d * (255 - a)) // 255 for c, d in ((r, br), (g, bg), (b, bb))) + (255,)

    def save(self, path, opaque=False):
        n = 3 if opaque else 4
        raw = b''.join(b'\0' + bytes(v for px in row for v in px[:n]) for row in self.p)

        def chunk(tag, data):
            return struct.pack('>I', len(data)) + tag + data + struct.pack('>I', zlib.crc32(tag + data))

        with open(path, 'wb') as f:
            f.write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', self.w, self.h, 8, 2 if opaque else 6, 0, 0, 0))
                    + chunk(b'IDAT', zlib.compress(raw, 9)) + chunk(b'IEND', b''))


def rgb(s, a=255):
    return (int(s[0:2], 16), int(s[2:4], 16), int(s[4:6], 16), a)


INK, WHITE, SHADOW = rgb('17151c'), rgb('ffffff'), (0, 0, 0, 90)

# ---------------------------------------------------------------- sprites


def car(paint=('e3262f', '9c1622', 'ff6a63')):
    """Rear view, 76x71. Coordinates are taken from the reference picture (x-82, y-237)."""
    c = Canvas(76, 71)
    red, dark, light = (rgb(v) for v in paint)
    c.ellipse(38, 63, 38, 8, SHADOW)
    for x in (11, 57):                                  # front tires
        c.rect(x, 9, 8, 13, INK)
    for x in (1, 61):                                   # rear tires
        c.rect(x, 38, 14, 26, INK)
        for y in (44, 51, 58):
            c.rect(x + 2, y, 10, 2, rgb('3b3942'))
    c.poly([(29, 2), (47, 2), (56, 30), (20, 30)], red, INK)        # nose
    c.rect(36, 4, 5, 12, WHITE)
    c.rect(17, 24, 42, 35, INK)                         # body
    c.rect(18, 25, 40, 33, red)
    c.rect(21, 26, 6, 9, light)
    c.rect(49, 26, 6, 9, dark)
    c.box(28, 17, 20, 14, INK, INK)                     # cockpit
    c.rect(31, 24, 14, 3, WHITE)
    c.rect(36, 17, 5, 4, WHITE)
    c.box(2, 36, 72, 11, red, INK)                      # wing
    c.rect(4, 38, 68, 2, light)
    for x in (2, 68):
        c.box(x, 31, 6, 18, red, INK)
    c.rect(19, 49, 8, 4, rgb('ffb02e'))                 # tail lights
    c.rect(49, 49, 8, 4, rgb('ffb02e'))
    c.box(28, 52, 20, 9, INK, INK)                      # exhaust
    c.rect(31, 54, 5, 4, rgb('8b8894'))
    c.rect(40, 54, 5, 4, rgb('8b8894'))
    return c


def rock():
    c = Canvas(44, 31)
    c.ellipse(22, 26, 22, 5, SHADOW)
    c.poly([(2, 26), (4, 14), (12, 3), (27, 1), (37, 9), (42, 26)], rgb('8d8a96'), INK)
    c.poly([(8, 14), (14, 5), (25, 4), (21, 13)], rgb('c3c1cb'))
    c.poly([(24, 13), (36, 11), (40, 25), (22, 25)], rgb('65626e'))
    c.rect(1, 26, 43, 2, INK)
    return c


def bollard():
    c = Canvas(24, 46)
    c.ellipse(12, 41, 12, 5, SHADOW)
    c.box(5, 1, 14, 38, rgb('ff8a1f'), INK)
    c.rect(6, 9, 12, 6, rgb('fff3df'))
    c.rect(6, 23, 12, 6, rgb('fff3df'))
    for y in range(2, 38):
        for x in range(15, 18):
            r, g, b, _ = c.p[y][x]
            c.p[y][x] = (r * 4 // 5, g * 4 // 5, b * 4 // 5, 255)
    c.box(2, 37, 20, 6, rgb('2b2933'), INK)
    return c


def star():
    c = Canvas(30, 36)
    c.ellipse(15, 32, 8, 3, SHADOW)
    pts = []
    for i in range(10):
        r = 14 if i % 2 == 0 else 6.5
        a = -math.pi / 2 + i * math.pi / 5
        pts.append((15 + r * math.cos(a), 14.5 + r * math.sin(a)))
    c.poly(pts, rgb('ffd21f'), rgb('7a4a00'))
    c.rect(12, 9, 3, 5, rgb('fff3a0'))
    return c


def flower(petal):
    c = Canvas(9, 11)
    c.rect(4, 7, 1, 4, rgb('2f7d24'))
    for x, y in ((3, 0), (0, 3), (6, 3), (3, 6)):
        c.rect(x, y, 3, 3, rgb(petal))
    c.rect(3, 3, 3, 3, rgb('ffd93b'))
    return c


def bouquet(a, b, d):
    """Three flowers together, so the roadside looks dense with few widgets."""
    c = Canvas(21, 17)
    c.paste(flower(a), 6, 0)
    c.paste(flower(b), 0, 5)
    c.paste(flower(d), 12, 6)
    return c


# ---------------------------------------------------------------- font and HUD
FONT = {
    '0': '111101101101111', '1': '010110010010111', '2': '111001111100111', '3': '111001111001111',
    '4': '101101111001001', '5': '111100111001111', '6': '111100111101111', '7': '111001001001001',
    '8': '111101111101111', '9': '111101111001111', 'A': '010101111101101', 'C': '111100100100111',
    'E': '111100111100111', 'B': '110101110101110', 'D': '110101101101110',
    'F': '111100110100100', 'L': '100100100100111', 'N': '110101101101101', 'P': '111101111100100',
    'U': '101101101101111', '-': '000000111000000', '.': '000000000000010', 'I': '111010010010111', 'X': '101101010101101', 'G': '111100101101111', 'H': '101101111101101', 'K': '101101110101101',
    'M': '101111111101101', 'O': '111101101101111', 'R': '110101110101101', 'S': '111100111001111',
    'T': '111010010010010', 'V': '101101101101010', '/': '001001010100100', ' ': '000000000000000',
}


def text(c, x, y, s, color, scale=2):
    for ch in s:
        for i, bit in enumerate(FONT[ch]):
            if bit == '1':
                c.rect(x + (i % 3) * scale, y + (i // 3) * scale, scale, scale, color)
        x += 4 * scale


def glyph(d, color):
    c = Canvas(6, 10)
    text(c, 0, 0, d, color)
    return c


def hud(width, label=None, label_x=0):
    c = Canvas(width, 18, INK)
    if label:
        text(c, label_x, 4, label, WHITE if label == 'SCORE' else rgb('ffd93b'))
    return c


def game_over():
    c = Canvas(168, 36, INK)
    text(c, 14, 8, 'GAME OVER', WHITE, 4)
    return c


def button(label, width, pressed):
    c = Canvas(width, 40, INK)
    c.rect(2, 2, width - 4, 36, rgb('c99100' if pressed else 'ffd21f'))
    if not pressed:
        c.rect(2, 2, width - 4, 3, rgb('fff3a0'))
    text(c, (width - (len(label) * 16 - 4)) // 2, 10, label, INK, 4)
    return c


# ---------------------------------------------------------------- background
DAY = {'sky': ('4aa8e8', '63b9ee', '82caf3', 'a8dcf8'), 'hills': ('5c9a62', '4d8757'),
       'road': ('63666f', '5f626b'), 'line': 'f4f4f4', 'curb': ('e8e8e8', 'd93a34'), 'grass': ('5bbf3e', '52ad37')}
NIGHT = {'sky': ('0b1030', '121942', '1a2354', '263066'), 'hills': ('1d3a37', '17302f'),
         'road': ('34363f', '30323b'), 'line': 'b9bccb', 'curb': ('a9abbb', '7e2a33'), 'grass': ('1e4a2c', '1a4127')}


def sky(colors=DAY):
    c = Canvas(W, HORIZON)
    for i, col in enumerate(colors['sky']):
        c.rect(0, i * 24, W, 24, rgb(col))
    if colors is DAY:
        for x, y in ((38, 40), (172, 30), (132, 62)):
            c.rect(x + 6, y, 14, 4, WHITE)
            c.rect(x, y + 4, 34, 6, WHITE)
            c.rect(x + 2, y + 10, 30, 2, rgb('d9effc'))
    else:
        stars = ((12, 34), (31, 9), (47, 52), (58, 21), (74, 40), (89, 6), (97, 58), (108, 27), (121, 47),
                 (134, 12), (146, 36), (155, 60), (163, 8), (171, 50), (209, 18), (217, 55), (226, 33), (233, 7),
                 (22, 57), (66, 63), (114, 4), (203, 62))
        for i, (x, y) in enumerate(stars):
            size = 2 if i % 5 == 0 else 1
            c.rect(x, y, size, size, rgb('fdf6c8' if i % 3 else 'ffffff'))
        for y in range(30, 58):                         # crescent moon
            for x in range(178, 206):
                if (x - 192) ** 2 + (y - 44) ** 2 <= 121 and (x - 197) ** 2 + (y - 40) ** 2 > 100:
                    c.put(x, y, rgb('ffe9a0'))
    c.poly([(0, 78), (31, 68), (63, 84), (96, 76), (120, 96), (0, 96)], rgb(colors['hills'][0]))
    c.poly([(110, 96), (150, 74), (183, 86), (214, 66), (240, 74), (240, 96)], rgb(colors['hills'][1]))
    return c


def ground(frame, colors=DAY, frames=6):
    """Grass, road, curbs and lane dashes. Successive frames move the stripes toward the viewer."""
    period = 60
    c = Canvas(W, H - HORIZON)
    for y in range(HORIZON, H):
        on = ((depth_of(y + 0.5) - frame * period / frames) % period) < period / 2
        hw = half_width(y + 0.5)
        curb = max(1.0, hw * 0.09)
        line = max(0.5, hw * 0.014)
        shade = 0 if on else 1
        for x in range(W):
            dx = abs(x + 0.5 - CENTER)
            if dx < hw:
                col = colors['road'][shade]
                if on and abs(dx - hw / 3) <= line:
                    col = colors['line']
            elif dx < hw + curb:
                col = colors['curb'][shade]
            else:
                col = colors['grass'][shade]
            c.p[y - HORIZON][x] = rgb(col)
    return c


# ---------------------------------------------------------------- output
# Sizes relative to an object next to the car. Must match SCALES in Projection.hpp.
SCALES = (0.17, 0.25, 0.35, 0.46, 0.58, 0.72, 0.86, 1.0)
FLOWER_SCALES = (0.3, 0.55, 0.8, 1.1)
FRAMES = 6


def build():
    out = {'sky': (sky(), True), 'sky_night': (sky(NIGHT), True), 'car': (car(), False), 'car_bonus': (car(('ffd21f', 'b57f00', 'fff3a0')), False), 'gameover': (game_over(), True),
           'hud_score': (hud(92, 'SCORE', 5), True), 'hud_speed': (hud(74, 'KM/H', 37), True)}
    for name, label, width, color in (('star', 'STAR', 62, 'ffd21f'), ('miss', 'MISS', 62, 'ff6a63'),
                                      ('bonus', 'X2', 40, 'ffd21f')):
        panel = Canvas(width, 18, INK)
        text(panel, 5, 4, label, rgb(color))
        out['hud_' + name] = (panel, True)
    header = Canvas(150, 16, INK)
    text(header, 37, 3, 'LAST 5 SEC', rgb('ffd93b'))
    out['bb_header'] = (header, True)
    more = Canvas(150, 13, INK)
    text(more, 63, 1, '...', WHITE)
    out['bb_more'] = (more, True)
    for name, label, color in (('start', 'START', 'ffffff'), ('star', 'STAR', 'ffd21f'), ('miss', 'MISS', 'ff6a63'),
                               ('combo', 'COMBO', 'ffd21f'), ('crash', 'CRASH', 'ff6a63'), ('left', 'LEFT', '82caf3'),
                               ('right', 'RIGHT', '82caf3'), ('speed', 'SPEED UP', 'c58bff')):
        row = Canvas(150, 13, INK)
        text(row, 6, 1, '-', WHITE)              # a minus sign, then room for two digits
        text(row, 22, 1, '.', WHITE)             # around the decimal point
        text(row, 56, 1, label, rgb(color))
        out['bb_' + name] = (row, True)
    for label, width in (('START', 120), ('RESTART', 140)):
        out['button_%s' % label.lower()] = (button(label, width, False), True)
        out['button_%s_pressed' % label.lower()] = (button(label, width, True), True)
    for f in range(FRAMES):
        out['ground_%d' % f] = (ground(f), True)
        out['ground_night_%d' % f] = (ground(f, NIGHT), True)
    for name, make in (('rock', rock), ('bollard', bollard), ('item', star)):
        master = make()
        for i, s in enumerate(SCALES):
            out['%s_%d' % (name, i)] = (master.scaled(s), False)
    pink, red, violet, white = 'ff7ab8', 'ff6a4d', 'c58bff', 'fdfdfd'
    for k, petals in enumerate(((pink, red, violet), (red, white, pink), (violet, pink, white))):
        for i, s in enumerate(FLOWER_SCALES):
            out['flower_%d_%d' % (k, i)] = (bouquet(*petals).scaled(s), False)
    for d in range(10):
        out['digit_white_%d' % d] = (glyph(str(d), WHITE), False)
        out['digit_yellow_%d' % d] = (glyph(str(d), rgb('ffd93b')), False)
    return out


def preview(images, path):
    c = Canvas(W, H, rgb('000000'))
    img = lambda n: images[n][0]
    c.paste(img('sky'), 0, 0)
    c.paste(img('ground_0'), 0, HORIZON)
    for i in range(18):
        y = screen_y((i * 19) % 342)
        s = half_width(y) / half_width(NEAR_Y)
        sp = img('flower_%d_%d' % (i % 3, min(3, int(s * 3))))
        x = CENTER + (1 if i & 1 else -1) * (half_width(y) * 1.15 + sp.w / 2 + (i * 17) % 40 * s)
        c.paste(sp, int(x) - sp.w // 2, int(y) - sp.h)
    for name, lane, depth in (('bollard', 2, 40), ('rock', 0, 130), ('item', 1, 150), ('bollard', 2, 200)):
        y = screen_y(depth)
        s = half_width(y) / half_width(NEAR_Y)
        level = min(range(len(SCALES)), key=lambda i: abs(SCALES[i] - s))
        sp = img('%s_%d' % (name, level))
        c.paste(sp, int(CENTER + (lane - 1) * half_width(y) * 2 / 3) - sp.w // 2, int(y) - sp.h)
    c.paste(img('car'), CENTER - 38, 237)
    c.paste(img('hud_score'), 6, 6)
    c.paste(img('hud_speed'), 160, 6)
    for i, d in enumerate('1250'):
        c.paste(img('digit_white_' + d), 6 + 53 + i * 8, 10)
    for i, d in enumerate('85'):
        c.paste(img('digit_yellow_' + d), 160 + 17 + i * 8, 10)
    c.scaled(3).save(path, True)


def main():
    images = build()
    target = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'TouchGFX', 'assets', 'images')
    os.makedirs(target, exist_ok=True)
    for name, (canvas, opaque) in images.items():
        canvas.save(os.path.join(target, name + '.png'), opaque)
    print(len(images), 'images')
    if len(sys.argv) == 3 and sys.argv[1] == '--preview':
        preview(images, sys.argv[2])


if __name__ == '__main__':
    main()
