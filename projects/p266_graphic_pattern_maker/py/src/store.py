"""Canvas entity container and pattern library registry."""

from parser import valid_dims, valid_pattern_dims


class Canvas:
    def __init__(self, width, height):
        self.width = width
        self.height = height
        self.cells = [0] * (width * height)

    def index(self, x, y):
        return y * self.width + x

    def inside(self, x, y):
        return 0 <= x < self.width and 0 <= y < self.height

    def get(self, x, y):
        return self.cells[self.index(x, y)]

    def put(self, x, y, value):
        self.cells[self.index(x, y)] = value

    def clone_cells(self):
        return list(self.cells)

    def fill_from(self, other):
        if len(other) != len(self.cells):
            return False
        for i in range(len(self.cells)):
            self.cells[i] = other[i]
        return True

    def total_cells(self):
        return self.width * self.height


class Pattern:
    def __init__(self, name, width, height, cells):
        self.name = name
        self.width = width
        self.height = height
        self.cells = cells

    def cell(self, px, py):
        return self.cells[py * self.width + px]


class PatternLibrary:
    def __init__(self):
        self.patterns = {}

    def add(self, pattern):
        if pattern.name in self.patterns:
            return False
        self.patterns[pattern.name] = pattern
        return True

    def find(self, name):
        if name not in self.patterns:
            return None
        return self.patterns[name]

    def count(self):
        return len(self.patterns)

    def clear(self):
        self.patterns = {}


def make_canvas(width, height):
    if not valid_dims(width, height):
        return None
    return Canvas(width, height)


def make_pattern(name, width, height, cells):
    if not valid_pattern_dims(width, height):
        return None
    if len(cells) != width * height:
        return None
    if len(name) == 0 or len(name) > 16:
        return None
    return Pattern(name, width, height, list(cells))
