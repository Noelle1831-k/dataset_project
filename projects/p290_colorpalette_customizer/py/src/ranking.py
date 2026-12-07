import parser
import query


def ranked(colors, low, high):
    selected = query.filter_range(colors, low, high)
    selected.sort(key=lambda pair: (-query.luminance(pair[1]), pair[0]))
    return selected


def rank_text(palette, requested, low, high):
    selected = ranked(palette.colors, low, high)
    if not selected or requested == 0:
        return "RANK NONE"
    limit = min(requested, len(selected))
    lines = []
    place = 0
    while place < limit:
        index, color = selected[place]
        lum = query.luminance(color)
        hex_code = parser.format_hex(color.r, color.g, color.b)
        lines.append("RANK " + str(place + 1) + " " + str(index) + " " + hex_code + " " + str(lum))
        place += 1
    return "\n".join(lines)
