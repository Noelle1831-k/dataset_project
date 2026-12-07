"""Photo canvas containers: deterministic pixel generation, lookup and capacity."""

MAX_IMAGES = 64
MAX_DIM = 64
CHANNELS = 3


class Image:
    def __init__(self, ident, width, height, seed):
        self.ident = ident
        self.width = width
        self.height = height
        self.count = width * height
        self.pixels = [0] * (self.count * CHANNELS)
        self.last_filter = "-"
        self.applied = 0
        self.generate(seed)

    def generate(self, seed):
        for idx in range(self.count):
            r = (idx * 37 + seed * 11) % 256
            g = (idx * 53 + seed * 17 + 7) % 256
            b = (idx * 97 + seed * 23 + 13) % 256
            base = idx * CHANNELS
            self.pixels[base] = r
            self.pixels[base + 1] = g
            self.pixels[base + 2] = b

    def snapshot(self):
        return (self.pixels[:], self.last_filter, self.applied)

    def restore(self, snap):
        pixels, last_filter, applied = snap
        self.pixels = pixels[:]
        self.last_filter = last_filter
        self.applied = applied


class Store:
    def __init__(self, capacity=MAX_IMAGES):
        self.capacity = capacity
        self.items = {}
        self.history = {}

    def size(self):
        return len(self.items)

    def has(self, ident):
        return ident in self.items

    def full(self):
        return len(self.items) >= self.capacity

    def get(self, ident):
        return self.items.get(ident)

    def add(self, ident, width, height, seed):
        if ident in self.items or len(self.items) >= self.capacity:
            return None
        image = Image(ident, width, height, seed)
        self.items[ident] = image
        self.history[ident] = []
        return image

    def ids(self):
        return sorted(self.items.keys())

    def stack(self, ident):
        return self.history.get(ident)
