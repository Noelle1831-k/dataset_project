from parser import MAX_IMAGES


class Image:
    """Flat interleaved RGB canvas owned by the store."""

    __slots__ = ("iid", "w", "h", "pix")

    def __init__(self, iid, w, h, pix):
        self.iid = iid
        self.w = w
        self.h = h
        self.pix = pix

    def clone(self):
        return Image(self.iid, self.w, self.h, list(self.pix))

    def offset(self, x, y):
        return (y * self.w + x) * 3

    def pixel(self, x, y):
        pos = self.offset(x, y)
        return self.pix[pos], self.pix[pos + 1], self.pix[pos + 2]

    def put(self, x, y, r, g, b):
        pos = self.offset(x, y)
        self.pix[pos] = r
        self.pix[pos + 1] = g
        self.pix[pos + 2] = b


class Store:
    """Dictionary-backed image collection with a hard capacity."""

    def __init__(self):
        self.images = {}

    def count(self):
        return len(self.images)

    def has(self, iid):
        return iid in self.images

    def get(self, iid):
        return self.images.get(iid)

    def add(self, image):
        if len(self.images) >= MAX_IMAGES:
            return False
        self.images[image.iid] = image
        return True

    def remove(self, iid):
        if iid in self.images:
            del self.images[iid]
            return True
        return False

    def all_images(self):
        return [self.images[key] for key in sorted(self.images)]

    def ids(self):
        return sorted(self.images)
