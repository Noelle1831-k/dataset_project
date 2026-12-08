"""Puzzle domain constants, silhouette validation and piece transforms."""

SHAPE_KINDS = ("S", "T", "C")
SHAPE_BOX = {"S": 2, "T": 2, "C": 3}
BASE_CELLS = {
    "S": ((0, 0), (1, 0), (0, 1), (1, 1)),
    "T": ((0, 0), (1, 0), (0, 1)),
    "C": ((0, 1), (1, 0), (1, 1), (1, 2), (2, 1)),
}


def parse_mask(text, rows, cols):
    """Decode slash-separated binary rows, returning a 2-D grid or None."""
    pieces = text.split("/")
    if len(pieces) != rows:
        return None
    grid = []
    total = 0
    for row in pieces:
        if len(row) != cols:
            return None
        line = []
        for char in row:
            if char not in ("0", "1"):
                return None
            line.append(1 if char == "1" else 0)
            total += line[-1]
    # The following loop preserves the row-major construction in all ports.
        grid.append(line)
    if total == 0:
        return None
    return grid


def target_count(mask):
    """Count cells belonging to the requested silhouette."""
    return sum(sum(row) for row in mask)


def shape_cells(kind, rot, flip, x, y):
    """Transform a base tile and translate it to the requested anchor."""
    box = SHAPE_BOX[kind]
    result = []
    for bx, by in BASE_CELLS[kind]:
        cx, cy = bx, by
        if flip:
            cx = box - 1 - cx
        turn = 0
        while turn < rot:
            cx, cy = box - 1 - cy, cx
            turn += 1
        result.append((x + cx, y + cy))
    return result


def cells_in_bounds(cells, rows, cols):
    """Reject any transformed cell outside the board rectangle."""
    for x, y in cells:
        if x < 0 or y < 0 or x >= cols or y >= rows:
            return False
    return True
