#!/usr/bin/env python3
"""
Genera el icono de harbour-chooser al estilo de las apps nativas de Sailfish OS:
forma circular a sangre, degradado morado y glifo blanco del punto/anillo de
Chooser. Ejecutar desde la raíz del proyecto:

    python3 tools/generate_icons.py
"""

import math
import os

from PIL import Image, ImageDraw, ImageFilter

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
S = 2048  # se dibuja al doble y se reduce con LANCZOS

WHITE = (255, 255, 255, 255)
TOP = (124, 54, 168)
BOTTOM = (74, 13, 102)


def mix(a, b, t):
    return tuple(int(a[i] + (b[i] - a[i]) * t) for i in range(3))


def background():
    image = Image.new("RGBA", (S, S), (0, 0, 0, 0))

    gradient = Image.new("RGB", (S, S))
    draw = ImageDraw.Draw(gradient)
    for y in range(S):
        draw.line([(0, y), (S, y)], fill=mix(TOP, BOTTOM, y / (S - 1)))

    # Luz diagonal, como los iconos de Jolla.
    glow = Image.new("RGBA", (S, S), (0, 0, 0, 0))
    glow_draw = ImageDraw.Draw(glow)
    glow_draw.ellipse((-S * 0.35, -S * 0.55, S * 0.95, S * 0.45),
                      fill=(255, 255, 255, 38))
    glow = glow.filter(ImageFilter.GaussianBlur(S // 12))
    body = Image.alpha_composite(gradient.convert("RGBA"), glow)

    mask = Image.new("L", (S, S), 0)
    ImageDraw.Draw(mask).ellipse((0, 0, S - 1, S - 1), fill=255)
    body.putalpha(mask)
    return body


def glyph(draw):
    c = S / 2.0
    dot = S * 0.205
    ring = S * 0.345
    ring_stroke = S * 0.040

    # Punto central: el dedo elegido.
    draw.ellipse((c - dot, c - dot, c + dot, c + dot), fill=WHITE)

    # Anillo de selección.
    draw.arc((c - ring, c - ring, c + ring, c + ring),
             0, 360, fill=WHITE, width=int(ring_stroke))

    # Dos ondas exteriores.
    outer = S * 0.455
    stroke = S * 0.024
    box = (c - outer, c - outer, c + outer, c + outer)
    draw.arc(box, 20, 100, fill=WHITE, width=int(stroke))
    draw.arc(box, 200, 280, fill=WHITE, width=int(stroke))


def generate():
    image = background()
    glyph(ImageDraw.Draw(image))

    master = image.resize((1024, 1024), Image.LANCZOS)
    master.save(os.path.join(ROOT, "icons", "harbour-chooser-master.png"))

    for size in (86, 108, 128, 172, 256):
        folder = os.path.join(ROOT, "icons", "{}x{}".format(size, size))
        os.makedirs(folder, exist_ok=True)
        image.resize((size, size), Image.LANCZOS).save(
            os.path.join(folder, "harbour-chooser.png"))

    print("Iconos generados en", os.path.join(ROOT, "icons"))


if __name__ == "__main__":
    generate()
