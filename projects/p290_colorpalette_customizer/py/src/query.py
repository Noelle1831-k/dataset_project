def luminance(color):
    return (299 * color.r + 587 * color.g + 114 * color.b) // 1000


def color_in_range(color, low, high):
    value = luminance(color)
    return low <= value <= high


def has_color(colors, r, g, b):
    for color in colors:
        if color.r == r and color.g == g and color.b == b:
            return True
    return False


def filter_range(colors, low, high):
    selected = []
    if low > high:
        return selected
    index = 0
    while index < len(colors):
        color = colors[index]
        if color_in_range(color, low, high):
            selected.append((index, color))
        index += 1
    return selected
