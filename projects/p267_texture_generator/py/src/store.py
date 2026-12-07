"""Layer containers, ordered lookup and the shared checksum primitive."""

MODULUS = 1000003


class Layer:
    """One rectangular byte grid plus its generation seed."""

    def __init__(self, lid, width, height, seed):
        self.id = lid
        self.w = width
        self.h = height
        self.seed = seed
        self.pixels = [0] * (width * height)

    def clone(self):
        copy = Layer(self.id, self.w, self.h, self.seed)
        copy.pixels = list(self.pixels)
        return copy

    def inside(self, x, y):
        return 0 <= x < self.w and 0 <= y < self.h

    def get(self, x, y):
        return self.pixels[y * self.w + x]

    def put(self, x, y, value):
        self.pixels[y * self.w + x] = value


class Store:
    """Insertion-ordered layer registry."""

    def __init__(self):
        self.layers = {}
        self.order = []

    def has(self, lid):
        return lid in self.layers

    def get(self, lid):
        return self.layers.get(lid)

    def add(self, layer):
        self.layers[layer.id] = layer
        self.order.append(layer.id)

    def remove(self, lid):
        if lid in self.layers:
            del self.layers[lid]
        if lid in self.order:
            self.order.remove(lid)

    def count(self):
        return len(self.order)

    def ids(self):
        return list(self.order)


def checksum(layer):
    """Order-sensitive rolling checksum, identical in all four ports."""
    acc = 0
    for index in range(len(layer.pixels)):
        acc = (acc * 131 + layer.pixels[index] + index) % MODULUS
    return acc


def totals(layer):
    """Return (min, max, sum) over the grid; grids are never empty."""
    low = 255
    high = 0
    total = 0
    for value in layer.pixels:
        if value < low:
            low = value
        if value > high:
            high = value
        total += value
    return low, high, total


def distinct_count(layer):
    seen = set()
    for value in layer.pixels:
        seen.add(value)
    return len(seen)
