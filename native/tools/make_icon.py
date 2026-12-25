#!/usr/bin/env python3
"""Generate assets/app.ico (pure stdlib, no Pillow).

The icon is a rounded blue square with a white 'L' and two speed marks.
Small sizes are written as 32-bit BMP frames, large sizes as PNG frames.
"""
import math
import os
import struct
import zlib

SIZES = [16, 20, 24, 32, 40, 48, 64, 128, 256]


def clamp(x, a=0.0, b=1.0):
    return a if x < a else b if x > b else x


def smoothstep(e0, e1, x):
    t = clamp((x - e0) / (e1 - e0))
    return t * t * (3.0 - 2.0 * t)


def sd_round_rect(px, py, cx, cy, hx, hy, r):
    dx = abs(px - cx) - (hx - r)
    dy = abs(py - cy) - (hy - r)
    ax = max(dx, 0.0)
    ay = max(dy, 0.0)
    return math.hypot(ax, ay) + min(max(dx, dy), 0.0) - r


def inside_round_rect(px, py, cx, cy, hx, hy, r):
    return sd_round_rect(px, py, cx, cy, hx, hy, r) <= 0.0


def inside_capsule(px, py, x0, y0, x1, y1, r):
    """Distance from point to segment <= r."""
    vx, vy = x1 - x0, y1 - y0
    wx, wy = px - x0, py - y0
    t = clamp((wx * vx + wy * vy) / (vx * vx + vy * vy))
    dx = wx - t * vx
    dy = wy - t * vy
    return dx * dx + dy * dy <= r * r


def inside_icon_glyph(x, y):
    # Coordinates are normalized 0..1 on the icon canvas.
    # White 'L': vertical stem and foot as capsules.
    if inside_capsule(x, y, 0.355, 0.265, 0.355, 0.685, 0.072):
        return True
    if inside_capsule(x, y, 0.355, 0.705, 0.675, 0.705, 0.072):
        return True
    # Two speed marks to the upper right of the L.
    if inside_capsule(x, y, 0.545, 0.355, 0.735, 0.355, 0.038):
        return True
    if inside_capsule(x, y, 0.600, 0.485, 0.790, 0.485, 0.038):
        return True
    return False


def sample(u, v, size):
    """Return straight RGBA (0..255) at normalized position u,v."""
    # Inset slightly for small sizes so the rounded square does not
    # visually touch the icon cell edges.
    pad = 0.035
    margin = 0.015 if size <= 20 else 0.02
    px = (u - margin) / (1.0 - 2.0 * margin)
    py = (v - margin) / (1.0 - 2.0 * margin)
    # Outer rounded square
    if not inside_round_rect(px, py, 0.5, 0.5, 0.5, 0.5, 0.215):
        return (0, 0, 0, 0)
    # Soft vertical gradient #3274FF -> #1E4FD8 plus a subtle top-left sheen.
    t = clamp((px * 0.35 + py * 0.65))
    r0, g0, b0 = 0x36, 0x76, 0xFF
    r1, g1, b1 = 0x1F, 0x4C, 0xD6
    r = r0 + (r1 - r0) * t
    g = g0 + (g1 - g0) * t
    b = b0 + (b1 - b0) * t
    sheen = max(0.0, 1.0 - math.hypot(px - 0.22, py - 0.12) / 0.85) * 0.10
    r += (255 - r) * sheen
    g += (255 - g) * sheen
    b += (255 - b) * sheen
    # Slight inner top highlight line.
    edge_d = sd_round_rect(px, py, 0.5, 0.5, 0.5, 0.5, 0.215)
    if edge_d > -0.022 and py < 0.58:
        a = 0.16 * (1.0 - py / 0.58)
        r += (255 - r) * a
        g += (255 - g) * a
        b += (255 - b) * a
    # Glyph
    if inside_icon_glyph(px, py):
        return (255, 255, 255, 255)
    return (int(clamp(r, 0, 255) + 0.5), int(clamp(g, 0, 255) + 0.5), int(clamp(b, 0, 255) + 0.5), 255)


def render(size, ss=4):
    """Render RGBA bytes (top-down rows) at the requested pixel size."""
    out = bytearray()
    n = float(ss)
    for y in range(size):
        for x in range(size):
            ar = ag = ab = aa = 0.0
            for sy in range(ss):
                v = (y + (sy + 0.5) / n) / size
                for sx in range(ss):
                    u = (x + (sx + 0.5) / n) / size
                    r, g, b, a = sample(u, v, size)
                    if a:
                        ar += r * a
                        ag += g * a
                        ab += b * a
                        aa += a
            count = float(ss * ss)
            a = aa / count
            if a <= 0.0:
                out.extend((0, 0, 0, 0))
            else:
                out.extend((
                    int(clamp(ar / aa + 0.5, 0, 255)),
                    int(clamp(ag / aa + 0.5, 0, 255)),
                    int(clamp(ab / aa + 0.5, 0, 255)),
                    int(clamp(a + 0.5, 0, 255)),
                ))
    return bytes(out)


def png_chunk(tag, data):
    return struct.pack(">I", len(data)) + tag + data + struct.pack(">I", zlib.crc32(tag + data) & 0xFFFFFFFF)


def encode_png(size, rgba):
    raw = bytearray()
    stride = size * 4
    for y in range(size):
        raw.append(0)
        raw.extend(rgba[y * stride:(y + 1) * stride])
    ihdr = struct.pack(">IIBBBBB", size, size, 8, 6, 0, 0, 0)
    return (
        b"\x89PNG\r\n\x1a\n"
        + png_chunk(b"IHDR", ihdr)
        + png_chunk(b"IDAT", zlib.compress(bytes(raw), 9))
        + png_chunk(b"IEND", b"")
    )


def encode_dib(size, rgba):
    # BITMAPINFOHEADER with doubled height (XOR + AND masks), 32bpp BGRA bottom-up.
    header = struct.pack(
        "<IiiHHIIiiII",
        40, size, size * 2, 1, 32, 0, size * size * 4, 0, 0, 0, 0,
    )
    pixels = bytearray()
    for y in range(size - 1, -1, -1):
        row = rgba[y * size * 4:(y + 1) * size * 4]
        for x in range(size):
            r, g, b, a = row[x * 4:x * 4 + 4]
            pixels.extend((b, g, r, a))
    mask_stride = ((size + 31) // 32) * 4
    mask = bytes(mask_stride * size)
    return header + bytes(pixels) + mask


def main():
    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    out_path = os.path.join(root, "assets", "app.ico")
    os.makedirs(os.path.dirname(out_path), exist_ok=True)

    frames = []
    for size in SIZES:
        rgba = render(size, ss=4 if size <= 64 else 3)
        if size <= 48:
            blob = encode_dib(size, rgba)
        else:
            blob = encode_png(size, rgba)
        frames.append((size, blob))

    header = struct.pack("<HHH", 0, 1, len(frames))
    entries = b""
    offset = 6 + 16 * len(frames)
    for size, blob in frames:
        w = 0 if size >= 256 else size
        entries += struct.pack("<BBBBHHII", w, w, 0, 0, 1, 32, len(blob), offset)
        offset += len(blob)
    with open(out_path, "wb") as f:
        f.write(header + entries + b"".join(blob for _, blob in frames))
    print(f"wrote {out_path} ({os.path.getsize(out_path)} bytes, {len(frames)} frames)")


if __name__ == "__main__":
    main()
