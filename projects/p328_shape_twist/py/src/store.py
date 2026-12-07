"""Board, silhouette mask and oriented footprint storage for Shape Twist."""

BASE_SHAPES = {
    "S": ((0, 0), (1, 0), (0, 1), (1, 1)),
    "T": ((0, 0), (1, 0), (2, 0), (0, 1), (0, 2)),
    "C": ((1, 0), (0, 1), (1, 1), (2, 1), (1, 2)),
}

MASKS = ("FULL", "RING", "DIAG", "CORNER", "HALF")


def orient_cells(kind, rot, flip):
    out = []
    for base_x, base_y in BASE_SHAPES[kind]:
        x = -base_x if flip == 1 else base_x
        y = base_y
        step = 0
        while step < rot:
            x, y = y, -x
            step += 1
        out.append((x, y))
    min_x = min(point[0] for point in out)
    min_y = min(point[1] for point in out)
    shifted = [(px - min_x, py - min_y) for px, py in out]
    return tuple(sorted(shifted, key=lambda point: (point[1], point[0])))


def build_mask(width, height, mask):
    grid = []
    for y in range(height):
        row = []
        for x in range(width):
            keep = False
            if mask == "FULL":
                keep = True
            elif mask == "RING":
                keep = x == 0 or y == 0 or x == width - 1 or y == height - 1
            elif mask == "DIAG":
                keep = x == y
            elif mask == "CORNER":
                keep = (x == 0 or x == width - 1) and (y == 0 or y == height - 1)
            elif mask == "HALF":
                keep = x >= width // 2
            row.append(keep)
        grid.append(row)
    return grid


class Engine:
    def __init__(self, width, height, mask):
        self.w = width
        self.h = height
        self.mask = mask
        self.target = build_mask(width, height, mask)
        self.occupied = [[None for _ in range(width)] for _ in range(height)]
        self.pieces = {}
        self.order = []
        self.history = []


def create_engine(width, height, mask):
    return Engine(width, height, mask)


def in_bounds(engine, x, y):
    return x >= 0 and y >= 0 and x < engine.w and y < engine.h


def is_target(engine, x, y):
    if not in_bounds(engine, x, y):
        return False
    return engine.target[y][x]


def is_free(engine, x, y):
    if not in_bounds(engine, x, y):
        return False
    return engine.occupied[y][x] is None


def target_count(engine):
    total = 0
    for y in range(engine.h):
        for x in range(engine.w):
            if engine.target[y][x]:
                total += 1
    return total


def covered_count(engine):
    total = 0
    for y in range(engine.h):
        for x in range(engine.w):
            if engine.occupied[y][x] is not None:
                total += 1
    return total


def find_piece(engine, piece_id):
    if piece_id in engine.pieces:
        return engine.pieces[piece_id]
    return None
