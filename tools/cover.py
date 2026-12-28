"""ICON0 dan PIC1 untuk menu XMB (cairo + HarfBuzz)"""
import cairocffi as C, uharfbuzz as hb, freetype, math, sys; sys.path.insert(0, '.')
import icons
from PIL import Image
FT = freetype.Face('lpmq2.ttf')
def arabic(c, txt, px, cx, base):
    f = hb.Font(hb.Face(hb.Blob.from_file_path('lpmq2.ttf'))); f.scale = (px * 64, px * 64); b = hb.Buffer(); b.add_str(txt); b.guess_segment_properties(); hb.shape(f, b)
    x = cx - sum(p.x_advance for p in b.glyph_positions) / 128; FT.set_pixel_sizes(0, px); c.new_path()
    for g, p in zip(b.glyph_infos, b.glyph_positions):
        FT.load_glyph(g.codepoint, freetype.FT_LOAD_NO_HINTING | freetype.FT_LOAD_NO_BITMAP); ox, oy = x + p.x_offset / 64, base - p.y_offset / 64
        P = lambda v: (ox + v.x / 64, oy - v.y / 64); cur = [None]
        def mv(a, _): c.close_path() if cur[0] else None; c.move_to(*P(a)); cur[0] = P(a)
        def ln(a, _): c.line_to(*P(a)); cur[0] = P(a)
        def cn(q, a, _):
            (x0, y0), (x1, y1), (x2, y2) = cur[0], P(q), P(a); c.curve_to(x0 + (x1-x0)*2/3, y0 + (y1-y0)*2/3, x2 + (x1-x2)*2/3, y2 + (y1-y2)*2/3, x2, y2); cur[0] = (x2, y2)
        def cu(q, r, a, _): c.curve_to(*P(q), *P(r), *P(a)); cur[0] = P(a)
        FT.glyph.outline.decompose(None, mv, ln, cn, cu); c.close_path(); x += p.x_advance / 64
def paint(c, w, h, cx, cy, r, s):
    g = C.LinearGradient(0, 0, 0, h)
    for o, k in ((0, 0x14735F), (1, 0x072F2B)): g.add_color_stop_rgb(o, *(((k >> n) & 255) / 255 for n in (16, 8, 0)))
    c.set_source(g); c.paint(); c.set_line_width(1.1 * s)
    t = 64 * s; c.set_source_rgba(1, .97, .86, .085)
    for i in range(-6, int(w / t) + 7):
        for j in range(-3, int(h / t) + 4):
            for ox, oy in ((0, 0), (t / 2, t / 2)):
                X, Y = cx + (i - int(w / t) // 2) * t + ox, cy + (j - int(h / t) // 2) * t + oy
                icons.star8(c, X, Y, 24 * s); c.stroke(); icons.star8(c, X, Y, 13 * s, math.pi / 8); c.stroke()
    gl = C.RadialGradient(cx, cy, r * .3, cx, cy, r * 1.9); gl.add_color_stop_rgba(0, .16, .62, .5, .75); gl.add_color_stop_rgba(1, .1, .5, .42, 0); c.set_source(gl); c.paint()
    gold = C.LinearGradient(cx - r, cy - r, cx + r, cy + r); [gold.add_color_stop_rgb(*x) for x in ((0, .97, .86, .58), (.5, .84, .66, .32), (1, .96, .84, .55))]
    icons.star8(c, cx, cy, r); c.set_fill_rule(C.FILL_RULE_WINDING); c.set_source_rgba(.02, .17, .155, .93); c.fill()
    for q, lw in ((1, 2.2), (.9, .9)): icons.star8(c, cx, cy, r * q); c.set_line_width(lw * s); c.set_source(gold); c.stroke()
    return gold
def out(s, n, w, h): s.write_to_png('/tmp/x.png'); Image.open('/tmp/x.png').convert('RGB').resize((w, h), Image.LANCZOS).save(n)
K = 4
s = C.ImageSurface(C.FORMAT_RGB24, 144 * K, 80 * K); c = C.Context(s); c.scale(K, K); g = paint(c, 144, 80, 40, 40, 35, .62)
arabic(c, 'ٱقْرَأْ' if 0 else 'اِقْرَأْ', 22, 40, 47); c.set_source_rgb(.99, .96, .86); c.fill()
c.select_font_face('Inter', C.FONT_SLANT_NORMAL, C.FONT_WEIGHT_BOLD); c.set_font_size(16.5); c.move_to(79, 39); c.show_text('Tilawah'); c.select_font_face('Inter'); c.set_font_size(8.3); c.set_source_rgb(.76, .88, .81)
c.move_to(79.5, 52); c.show_text('Al-Qur’an +'); c.move_to(79.5, 62); c.show_text('terjemahan'); out(s, '../media/ICON0.PNG', 144, 80)
s = C.ImageSurface(C.FORMAT_RGB24, 480 * 3, 272 * 3); c = C.Context(s); c.scale(3, 3); g = paint(c, 480, 272, 352, 128, 98, 1)
arabic(c, 'اِقْرَأْ بِاسْمِ رَبِّكَ', 25, 352, 136); c.set_source_rgb(.99, .96, .86); c.fill()
out(s, '../media/PIC1.PNG', 480, 272)
# ---------- PS Vita (PNG 8-bit berindeks) ----------
def vout(s, n, w, h): s.write_to_png('/tmp/x.png'); Image.open('/tmp/x.png').convert('RGB').resize((w, h), Image.LANCZOS).quantize(256, method=Image.MEDIANCUT, dither=Image.FLOYDSTEINBERG).save('../vita/sce_sys/' + n, optimize=False)
def canvas(w, h, k): s = C.ImageSurface(C.FORMAT_RGB24, w * k, h * k); c = C.Context(s); c.scale(k, k); return s, c
def ink(c): c.set_source_rgb(.99, .96, .86)
s, c = canvas(128, 128, 4); paint(c, 128, 128, 64, 64, 56, .9); arabic(c, 'اِقْرَأْ', 31, 64, 75); ink(c); c.fill(); vout(s, 'icon0.png', 128, 128)
s, c = canvas(960, 544, 2); paint(c, 960, 544, 480, 272, 190, 2); arabic(c, 'اِقْرَأْ بِاسْمِ رَبِّكَ', 50, 480, 290); ink(c); c.fill(); vout(s, 'pic0.png', 960, 544)
s, c = canvas(840, 500, 2); paint(c, 840, 500, 610, 215, 165, 1.7); arabic(c, 'اِقْرَأْ بِاسْمِ رَبِّكَ', 43, 610, 230); ink(c); c.fill(); vout(s, 'livearea/contents/bg.png', 840, 500)
s, c = canvas(280, 158, 3); g = C.LinearGradient(0, 0, 0, 158); g.add_color_stop_rgb(0, .08, .45, .37); g.add_color_stop_rgb(1, .03, .2, .18); c.set_source(g); c.paint(); ink(c)
c.select_font_face('Inter', C.FONT_SLANT_NORMAL, C.FONT_WEIGHT_BOLD); c.set_font_size(38); w = c.text_extents('Tilawah')[4]; c.move_to(140 - w / 2, 78); c.show_text('Tilawah')
c.select_font_face('Inter'); c.set_font_size(14); c.set_source_rgb(.76, .88, .81); t = 'Al-Qur’an dan terjemahan'; w = c.text_extents(t)[4]; c.move_to(140 - w / 2, 106); c.show_text(t); vout(s, 'livearea/contents/startup.png', 280, 158)
