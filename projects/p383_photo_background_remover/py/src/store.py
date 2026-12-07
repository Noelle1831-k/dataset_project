"""Canvas entities, deterministic pixel synthesis and indexed lookup."""

from parser import Err, in_range, need_id

MAX_DIM = 64
MAX_IMAGES = 32


class Image:
    """A tone grid plus a subject/background mask and compositing colour."""

    def __init__(self, image_id, width, height, seed):
        self.image_id = image_id
        self.width = width
        self.height = height
        self.pixels = []
        self.mask = []
        self.replace_color = 255
        self.bg_tone = 0
        for row in range(height):
            for col in range(width):
                tone = (row * 61 + col * 37 + seed * 13) % 256
                self.pixels.append(tone)
                self.mask.append(0)

    def clone(self):
        other = Image.__new__(Image)
        other.image_id = self.image_id
        other.width = self.width
        other.height = self.height
        other.pixels = list(self.pixels)
        other.mask = list(self.mask)
        other.replace_color = self.replace_color
        other.bg_tone = self.bg_tone
        return other

    def index(self, x, y):
        return y * self.width + x

    def subject_count(self):
        total = 0
        for flag in self.mask:
            if flag == 0:
                total += 1
        return total

    def background_count(self):
        return len(self.mask) - self.subject_count()


class Store:
    """Ordered image registry with id lookup."""

    def __init__(self):
        self.order = []
        self.images = {}

    def lookup(self, image_id):
        need_id(image_id)
        image = self.images.get(image_id)
        if image is None:
            raise Err("NOTFOUND", image_id)
        return image

    def create(self, image_id, width, height, seed):
        need_id(image_id)
        if image_id in self.images:
            raise Err("EXISTS", image_id)
        if len(self.order) >= MAX_IMAGES:
            raise Err("RANGE")
        in_range(width, 1, MAX_DIM)
        in_range(height, 1, MAX_DIM)
        in_range(seed, 0, 1000)
        image = Image(image_id, width, height, seed)
        self.images[image_id] = image
        self.order.append(image_id)
        return image

    def restore(self, image):
        if image.image_id not in self.images:
            self.order.append(image.image_id)
        self.images[image.image_id] = image

    def discard(self, image_id):
        if image_id in self.images:
            del self.images[image_id]
            self.order = [item for item in self.order if item != image_id]

    def count(self):
        return len(self.order)

    def total_pixels(self):
        total = 0
        for image_id in self.order:
            total += len(self.images[image_id].pixels)
        return total


def corners_tone(image):
    """Floor mean of the four corner tones of a canvas."""
    w = image.width
    h = image.height
    a = image.pixels[image.index(0, 0)]
    b = image.pixels[image.index(w - 1, 0)]
    c = image.pixels[image.index(0, h - 1)]
    d = image.pixels[image.index(w - 1, h - 1)]
    return (a + b + c + d) // 4


def bbox_of(image):
    """Bounding box of subject pixels as (x1, y1, x2, y2) or None."""
    x1 = image.width
    y1 = image.height
    x2 = -1
    y2 = -1
    for y in range(image.height):
        for x in range(image.width):
            if image.mask[image.index(x, y)] != 0:
                continue
            if x < x1:
                x1 = x
            if y < y1:
                y1 = y
            if x > x2:
                x2 = x
            if y > y2:
                y2 = y
    if x2 < 0:
        return None
    return (x1, y1, x2, y2)
