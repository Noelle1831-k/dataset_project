"""Entity registries for images and filters plus deterministic pixel synthesis."""

MAX_IMAGES = 32
MAX_FILTERS = 64
MAX_PIXELS = 1024

class Image:
    def __init__(self, iid, w, h, seed):
        self.id = iid
        self.w = w
        self.h = h
        self.n = w * h
        self.rev = 0
        self.px = make_pixels(self.n, seed)
        self.history = []

class Filter:
    def __init__(self, fid, op, a, b, c, refs):
        self.id = fid
        self.op = op
        self.a = a
        self.b = b
        self.c = c
        self.refs = refs

def make_pixels(n, seed):
    """LCG synthesis: identical bit patterns across all four languages."""
    state = seed & 0x7FFFFFFF
    buf = []
    i = 0
    total = n * 3
    while i < total:
        state = (state * 1103515245 + 12345) & 0x7FFFFFFF
        buf.append((state >> 16) & 0xFF)
        i += 1
    return buf

class Store:
    def __init__(self):
        self.images = {}
        self.image_order = []
        self.filters = {}
        self.filter_order = []

    def find_image(self, iid):
        return self.images.get(iid)

    def find_filter(self, fid):
        return self.filters.get(fid)

    def add_image(self, img):
        self.images[img.id] = img
        self.image_order.append(img.id)

    def add_filter(self, filt):
        self.filters[filt.id] = filt
        self.filter_order.append(filt.id)
