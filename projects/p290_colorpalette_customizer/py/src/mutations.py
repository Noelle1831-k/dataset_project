import parser
import history
import query
from store import MAX_COLORS, MAX_PALETTES, Color
from store import find_palette, palette_count, create_palette, append_color


def clamp_channel(value):
    if value < 0:
        return 0
    if value > 255:
        return 255
    return value


def scale_signed(value, factor):
    if value < 0:
        return -(((-value) * factor) // 100)
    return (value * factor) // 100


def adjust_color(color, sat_delta, bright_delta, contrast_delta):
    gray = (color.r + color.g + color.b) // 3
    sat_factor = 100 + sat_delta
    r = gray + scale_signed(color.r - gray, sat_factor)
    g = gray + scale_signed(color.g - gray, sat_factor)
    b = gray + scale_signed(color.b - gray, sat_factor)
    r = clamp_channel(r)
    g = clamp_channel(g)
    b = clamp_channel(b)
    bright_factor = 100 + bright_delta
    r = clamp_channel(scale_signed(r, bright_factor))
    g = clamp_channel(scale_signed(g, bright_factor))
    b = clamp_channel(scale_signed(b, bright_factor))
    contrast_factor = 100 + contrast_delta
    r = clamp_channel(128 + scale_signed(r - 128, contrast_factor))
    g = clamp_channel(128 + scale_signed(g - 128, contrast_factor))
    b = clamp_channel(128 + scale_signed(b - 128, contrast_factor))
    return Color(r, g, b)


def palette_create(store, pid, name):
    if not parser.valid_id(pid) or not parser.valid_name(name):
        return "ERR SYNTAX"
    if find_palette(store, pid) is not None:
        return "ERR EXISTS"
    if palette_count(store) >= MAX_PALETTES:
        return "ERR CAPACITY"
    history.record(store)
    create_palette(store, pid, name)
    return "OK PAL " + pid


def swatch_add(store, pid, hex_text):
    palette = find_palette(store, pid)
    if palette is None:
        return "ERR NOTFOUND"
    rgb = parser.parse_hex(hex_text)
    if rgb is None:
        return "ERR SYNTAX"
    if query.has_color(palette.colors, rgb[0], rgb[1], rgb[2]):
        return "ERR DUP"
    if len(palette.colors) >= MAX_COLORS:
        return "ERR CAPACITY"
    history.record(store)
    color = Color(rgb[0], rgb[1], rgb[2])
    index = append_color(palette, color)
    return "OK ADD " + pid + " " + str(index) + " " + parser.format_hex(rgb[0], rgb[1], rgb[2])


def swatch_adjust(store, pid, index_text, sat_text, bright_text, contrast_text):
    palette = find_palette(store, pid)
    if palette is None:
        return "ERR NOTFOUND"
    index = parser.parse_int(index_text)
    sat = parser.parse_int(sat_text)
    bright = parser.parse_int(bright_text)
    contrast = parser.parse_int(contrast_text)
    if index is None or sat is None or bright is None or contrast is None:
        return "ERR SYNTAX"
    if not parser.in_range(index, 0, len(palette.colors) - 1):
        return "ERR RANGE"
    if not parser.in_range(sat, -100, 100):
        return "ERR RANGE"
    if not parser.in_range(bright, -100, 100) or not parser.in_range(contrast, -100, 100):
        return "ERR RANGE"
    history.record(store)
    color = palette.colors[index]
    tuned = adjust_color(color, sat, bright, contrast)
    palette.colors[index] = tuned
    return "OK ADJUST " + pid + " " + str(index) + " " + parser.format_hex(tuned.r, tuned.g, tuned.b)


def swatch_mix(store, pid, left_text, right_text, percent_text):
    palette = find_palette(store, pid)
    if palette is None:
        return "ERR NOTFOUND"
    left = parser.parse_int(left_text)
    right = parser.parse_int(right_text)
    percent = parser.parse_int(percent_text)
    if left is None or right is None or percent is None:
        return "ERR SYNTAX"
    if not parser.in_range(left, 0, len(palette.colors) - 1):
        return "ERR RANGE"
    if not parser.in_range(right, 0, len(palette.colors) - 1):
        return "ERR RANGE"
    if not parser.in_range(percent, 0, 100):
        return "ERR RANGE"
    if len(palette.colors) >= MAX_COLORS:
        return "ERR CAPACITY"
    history.record(store)
    a = palette.colors[left]
    b = palette.colors[right]
    r = (a.r * (100 - percent) + b.r * percent) // 100
    g = (a.g * (100 - percent) + b.g * percent) // 100
    blue = (a.b * (100 - percent) + b.b * percent) // 100
    color = Color(r, g, blue)
    index = append_color(palette, color)
    return "OK MIX " + pid + " " + str(index) + " " + parser.format_hex(r, g, blue)
