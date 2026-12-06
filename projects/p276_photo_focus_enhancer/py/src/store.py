"""Image grid containers and deterministic seed-based initialization."""

MAX_IMAGES = 32
MAX_DIM = 64
MAX_PIXELS = 4096
MAX_HISTORY = 1000


class Image:
    __slots__ = ("ident", "w", "h", "seed", "pixels", "history")

    def __init__(self, ident, w, h, seed):
        self.ident = ident
        self.w = w
        self.h = h
        self.seed = seed
        self.pixels = build_pixels(w, h, seed)
        self.history = []

    def index(self, x, y):
        return y * self.w + x


def build_pixels(w, h, seed):
    pixels = []
    base = (seed % 256) * 73 + 19
    for y in range(h):
        for x in range(w):
            value = (base + (y * w + x) * 37) % 256
            pixels.append(value)
    return pixels


class Store:
    def __init__(self):
        self.images = {}

    def count(self):
        return len(self.images)

    def get(self, ident):
        return self.images.get(ident)

    def create(self, ident, w, h, seed):
        if ident in self.images:
            return "EXISTS"
        if len(self.images) >= MAX_IMAGES:
            return "CAPACITY"
        self.images[ident] = Image(ident, w, h, seed)
        return None

    def ids(self):
        return list(self.images.keys())
