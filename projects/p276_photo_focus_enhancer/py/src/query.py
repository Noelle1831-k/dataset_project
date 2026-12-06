"""Range scanning and row-major pixel listing."""


def scan_pixels(image, low, high):
    found = []
    for y in range(image.h):
        for x in range(image.w):
            value = image.pixels[y * image.w + x]
            if value < low:
                continue
            if value > high:
                continue
            found.append((x, y, value))
    return found


def scan_range(store, ident, low, high):
    image = store.get(ident)
    if image is None:
        return "ERR NO_IMAGE"
    if low < 0 or low > 255 or high < 0 or high > 255 or low > high:
        return "ERR RANGE"
    found = scan_pixels(image, low, high)
    lines = []
    for x, y, value in found:
        lines.append("P %d %d %d" % (x, y, value))
    lines.append("END %d" % len(found))
    return "\n".join(lines)
