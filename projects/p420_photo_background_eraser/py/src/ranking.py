"""4-connected foreground components and deterministic top-K ranking."""

DIRS = ((1, 0), (-1, 0), (0, 1), (0, -1))


def label_components(canvas):
    """Iterative DFS over retained cells, collecting area and anchor coords."""
    seen = [False] * (canvas.w * canvas.h)
    comps = []
    for y in range(canvas.h):
        for x in range(canvas.w):
            if canvas.get(x, y) != 1:
                continue
            if seen[canvas.index(x, y)]:
                continue
            area = 0
            minx = x
            miny = y
            seen[canvas.index(x, y)] = True
            stack = [(x, y)]
            while stack:
                cx, cy = stack.pop()
                area += 1
                if cx < minx:
                    minx = cx
                if cy < miny:
                    miny = cy
                for dx, dy in DIRS:
                    nx = cx + dx
                    ny = cy + dy
                    if not canvas.inside(nx, ny):
                        continue
                    if canvas.get(nx, ny) != 1:
                        continue
                    idx = canvas.index(nx, ny)
                    if seen[idx]:
                        continue
                    seen[idx] = True
                    stack.append((nx, ny))
            comps.append({"area": area, "minx": minx, "miny": miny})
    return comps


def sort_key(comp):
    """Largest area first, then topmost, then leftmost."""
    return (-comp["area"], comp["miny"], comp["minx"])


def rank_components(canvas, depth):
    comps = label_components(canvas)
    comps.sort(key=sort_key)
    if depth < len(comps):
        return comps[:depth]
    return comps


def rank_line(canvas, depth):
    comps = rank_components(canvas, depth)
    parts = ["RANK", str(len(comps))]
    for comp in comps:
        token = str(comp["area"]) + ":" + str(comp["minx"]) + "," + str(comp["miny"])
        parts.append(token)
    return " ".join(parts)
