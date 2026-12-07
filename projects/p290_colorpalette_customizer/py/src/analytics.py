import parser
import query
import ranking


def stats_text(palette):
    colors = palette.colors
    if not colors:
        return "STATS 0 0 0 0 0 0 -1 NONE"
    total_r = 0
    total_g = 0
    total_b = 0
    total_lum = 0
    unique = set()
    for color in colors:
        total_r += color.r
        total_g += color.g
        total_b += color.b
        total_lum += query.luminance(color)
        unique.add((color.r, color.g, color.b))
    count = len(colors)
    avg_r = total_r // count
    avg_g = total_g // count
    avg_b = total_b // count
    avg_lum = total_lum // count
    best = ranking.ranked(colors, 0, 255)[0][1]
    best_hex = parser.format_hex(best.r, best.g, best.b)
    return "STATS " + str(count) + " " + str(avg_r) + " " + str(avg_g) + " " + str(avg_b) + " " + str(avg_lum) + " " + str(len(unique)) + " " + str(ranking.ranked(colors, 0, 255)[0][0]) + " " + best_hex
