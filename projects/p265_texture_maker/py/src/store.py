"""Canvas container, deterministic hash field and pixel access primitives."""

HASH_MOD = 1000003
HASH_SUB = 1000033
UNDO_CAP = 64


def mix_hash(seed, x, y, cell):
    h = (seed * 131 + x * 4099 + y * 65537 + cell * 7) % HASH_MOD
    h = (h * 31 + 17) % HASH_MOD
    h = (h * h + 13) % HASH_SUB
    return h


def clamp(value, low=0, high=255):
    if value < low:
        return low
    if value > high:
        return high
    return value


class Canvas:
    def __init__(self, width, height, base):
        self.width = width
        self.height = height
        self.grid = [clamp(base) for _ in range(width * height)]

    def index(self, x, y):
        return y * self.width + x

    def get(self, x, y):
        return self.grid[self.index(x, y)]

    def put(self, x, y, value):
        self.grid[self.index(x, y)] = value

    def copy_grid(self):
        return list(self.grid)

    def load(self, grid, width, height):
        self.grid = list(grid)
        self.width = width
        self.height = height

    def pixel_count(self):
        return self.width * self.height

    def hist(self):
        counts = [0] * 256
        for value in self.grid:
            counts[value] += 1
        return counts
