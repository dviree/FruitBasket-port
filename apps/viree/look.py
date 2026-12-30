"""The look the VIREE VI apps share: one list (viree.c fills it: a name, and at the right what it is set to) over a pinned
strip with two lines: what VIREE VI does just now (TEXT 0), and what the row under the selector does (TEXT 1)."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '../../sdk/layout'))
from phonekit import App, look, ui
from phonekit.look import pt
from phonekit.ui import *

VERSION = '1.0.0'
W, X, ROW_H, STRIP_H = 864, pt(16), pt(44), pt(74)
K_ON, K_OFF, K_DO = 1, 2, 3    # a row's icon: a setting that is on, one that is off, something to start (viree.c)


def icon(kind):
    """A home-screen icon: a white sign on VIREE VI's night to sunset."""
    from PIL import Image, ImageDraw
    n = 512
    im = Image.new('RGBA', (n, n))
    d = ImageDraw.Draw(im)
    stops = [(0, (36, 14, 76)), (.55, (150, 32, 104)), (1, (255, 122, 48))]
    for y in range(n):
        t = y / (n - 1)
        for (a, ca), (b, cb) in zip(stops, stops[1:]):
            if a <= t <= b:
                f = (t - a) / (b - a)
                d.line((0, y, n, y), fill=tuple(int(p + (q - p) * f) for p, q in zip(ca, cb)) + (255,))
                break
    w, hole = (255, 255, 255, 255), (150, 32, 104, 255)
    if kind == 'car':
        d.polygon([(150, 250), (196, 164), (316, 164), (362, 250)], fill=w)
        d.polygon([(186, 246), (214, 188), (298, 188), (326, 246)], fill=hole)
        d.rounded_rectangle((104, 240, 408, 336), 34, fill=w)
        for x in (130, 330):
            d.rounded_rectangle((x, 320, x + 52, 376), 12, fill=w)
            d.ellipse((x + 6, 266, x + 46, 306), fill=hole)
    elif kind == 'race':
        d.rounded_rectangle((132, 112, 150, 400), 8, fill=w)
        for r in range(4):
            for c in range(5):
                x, y = 150 + c * 46, 122 + r * 44
                d.rectangle((x, y, x + 45, y + 43), fill=w if (r + c) % 2 == 0 else (30, 16, 50, 255))
    elif kind == 'patches':
        for i, x in enumerate((230, 330, 180)):
            y = 160 + 96 * i
            d.rounded_rectangle((112, y - 9, 400, y + 9), 9, fill=w)
            d.ellipse((x - 32, y - 32, x + 32, y + 32), fill=w)
            d.ellipse((x - 15, y - 15, x + 15, y + 15), fill=hole)
    elif kind == 'weather':
        d.ellipse((118, 178, 246, 306), fill=w)
        d.ellipse((186, 126, 336, 276), fill=w)
        d.ellipse((286, 186, 404, 304), fill=w)
        d.rectangle((182, 226, 346, 305), fill=w)
        for x in (176, 256, 336):
            d.line((x, 334, x - 24, 392), fill=w, width=18)
    else:  # radio
        d.line((180, 196, 344, 116), fill=w, width=16)
        d.rounded_rectangle((104, 190, 408, 388), 34, fill=w)
        d.ellipse((132, 220, 268, 356), fill=hole)
        d.ellipse((172, 260, 228, 316), fill=w)
        for y in (232, 272):
            d.rounded_rectangle((292, y, 380, y + 18), 9, fill=hole)
        d.ellipse((316, 316, 356, 356), fill=hole)
    return im


def make(name, slug, kind, description, rows):
    path = os.path.join(HERE, '../%s/icon.png' % slug)
    app = App(author='dviree', name=name, slug=slug, glyph='APP_ICON_CAMERA_SMALL', icon=path, version=VERSION, tab_keys=True, description=description,
              about=dict(by='VIREE VI by dviree', links=[('GitHub', 'dviree', 'https://github.com/dviree/VIREE-VI')], note='Made with FruitBasket SDK'),
              **dict(look.app_args(), footer_height=STRIP_H))
    look.use(app, {0: name})

    def strip():
        def line(n, i, top, color, size):
            return label(n, ' ', 'WIDGET_SUBHEADER_TEXT', LP(ha='HALIGN_LEFT', va='VALIGN_TOP', m=(X, top, X, 0)), color=color, size=size,
                         binding=bind_text(TEXT(i)), wrap=True)
        return [panel('PAN_Strip', [rect('RECT_StripBg', color=look.CELL, lp=FILL()), rect('RECT_StripTop', color=look.HAIR, lp=LP(h=3)),
                                    line('TXT_Now', 0, pt(8), look.INK, pt(13)), line('TXT_Hint', 1, pt(32), look.GRAY, pt(12))],
                      LP(h=STRIP_H, va='VALIGN_BOTTOM'))]
    app.footer_items = strip

    def row(r):
        kind_ = lambda k: bind_if('Visible', r.icon, k + 1)   # (the host's icon is one more than ours: 0 is hidden)
        value = lambda n, c, k: label(n, ' ', 'WIDGET_SUBHEADER_TEXT', LP(ha='HALIGN_RIGHT', va='VALIGN_CENTER', m=(0, 0, X, 0)), color=c, size=pt(14),
                                      halign='RIGHT', binding=merge(bind_text(r.subtitle), kind_(k)))
        name_ = label('TXT_Name', ' ', 'WIDGET_SUBHEADER_TEXT', LP(ha='HALIGN_LEFT', va='VALIGN_CENTER', m=(X, 0, 0, 0)), color=look.INK, size=pt(16),
                      binding=bind_text(r.title))
        return [name_, value('TXT_On', look.LINK, K_ON), value('TXT_Off', look.GRAY, K_OFF), value('TXT_Do', look.GRAY, K_DO),
                rect('RECT_Sep', color=look.HAIR, lp=LP(h=3, va='VALIGN_BOTTOM', m=(X, 0, 0, 0)))]

    @app.screen
    def screen():
        return stack('STACK_Main', [ui.list_view('LIST_' + slug, rows=rows, row=row, w=W, row_h=ROW_H, gap=0, adjust=True, radius=0, bg=look.CELL,
                                                 focus_bg=look.HILITE, empty='Waiting for VIREE VI', lp=LP(W, ha='HALIGN_CENTER'))], LP(W), padding=0)
    return app


if __name__ == '__main__':   # the icons, drawn anew
    for slug, kind in (('vi_car', 'car'), ('vi_race', 'race'), ('vi_patches', 'patches'), ('vi_weather', 'weather'), ('vi_radio', 'radio')):
        icon(kind).resize((256, 256)).save(os.path.join(HERE, '../%s/icon.png' % slug))
