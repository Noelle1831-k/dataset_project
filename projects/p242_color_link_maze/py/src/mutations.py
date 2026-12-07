"""State transitions for anchors, links and their guard checks."""

from parser import MAX_PATH, cell_ok, color_ok
import history


def _dup_cell(coords):
    seen = []
    for cell in coords:
        if cell in seen:
            return True
        seen.append(cell)
    return False


def _gap_cell(coords):
    for i in range(1, len(coords)):
        r0, c0 = coords[i - 1]
        r1, c1 = coords[i]
        dr = r0 - r1
        if dr < 0:
            dr = -dr
        dc = c0 - c1
        if dc < 0:
            dc = -dc
        if dr + dc != 1:
            return True
    return False


def apply_node(store, color, r, c):
    """Register an anchor, painting its cell with the colour."""
    if not color_ok(color):
        return ("ERR", ["ERR COLOR"])
    if not cell_ok(store.rows, store.cols, r, c):
        return ("ERR", ["ERR RANGE"])
    if store.get(r, c) != 0:
        return ("ERR", ["ERR OCCUPIED"])
    if store.anchor_count(color) >= 2:
        return ("ERR", ["ERR LIMIT"])
    if not store.add_anchor(color, r, c):
        return ("ERR", ["ERR LIMIT"])
    store.put(r, c, color)
    history.push_node(store, color, r, c)
    count = store.anchor_count(color)
    line = "OK NODE %d %d %d %d" % (color, r, c, count)
    return ("OK", [line])


def apply_link(store, color, coords):
    """Validate and draw one orthogonal colour path."""
    if not color_ok(color):
        return ("ERR", ["ERR COLOR"])
    count = len(coords)
    if count < 2 or count > MAX_PATH:
        return ("ERR", ["ERR RANGE"])
    for r, c in coords:
        if not cell_ok(store.rows, store.cols, r, c):
            return ("ERR", ["ERR RANGE"])
    if store.anchor_count(color) != 2:
        return ("ERR", ["ERR ANCHOR"])
    if store.has_link(color):
        return ("ERR", ["ERR EXISTS"])
    if _dup_cell(coords):
        return ("ERR", ["ERR DUPCOORD"])
    if _gap_cell(coords):
        return ("ERR", ["ERR GAP"])
    ends = store.anchors_of(color)
    head = coords[0]
    tail = coords[count - 1]
    if not ((head == ends[0] and tail == ends[1]) or (head == ends[1] and tail == ends[0])):
        return ("ERR", ["ERR ENDPOINT"])
    for r, c in coords:
        cur = store.get(r, c)
        if cur != 0 and cur != color:
            return ("ERR", ["ERR BLOCKED"])
    prev = []
    for r, c in coords:
        prev.append(store.get(r, c))
    for r, c in coords:
        store.put(r, c, color)
    store.set_link(color, coords)
    history.push_link(store, color, coords, prev)
    added = 100 + 10 * (count - 2)
    line = "OK LINK %d %d %d" % (color, count, added)
    return ("OK", [line])
