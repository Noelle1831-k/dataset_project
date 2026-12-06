"""Focus metric and deterministic top-K image ranking."""


def focus_score(image):
    total = 0
    width = image.w
    height = image.h
    for y in range(height):
        for x in range(width):
            index = y * width + x
            if x + 1 < width:
                total += abs(image.pixels[index] - image.pixels[index + 1])
            if y + 1 < height:
                total += abs(image.pixels[index] - image.pixels[index + width])
    return total


def rank_rows(store, limit):
    rows = []
    for ident in store.ids():
        image = store.get(ident)
        total = sum(image.pixels)
        rows.append((ident, focus_score(image), total))
    rows.sort(key=lambda row: (-row[1], row[0]))
    return rows[:limit]


def rank_images(store, limit):
    if limit < 1 or limit > 1000:
        return "ERR K"
    rows = rank_rows(store, limit)
    lines = []
    position = 1
    for ident, focus, total in rows:
        lines.append("RANK %d %s %d %d" % (position, ident, focus, total))
        position += 1
    lines.append("END %d" % len(rows))
    return "\n".join(lines)
