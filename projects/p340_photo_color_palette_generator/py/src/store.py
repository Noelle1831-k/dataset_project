"""Canvas containers, registry lookup and sentinel state management."""

UNSET = -1
MAX_DIM = 256
MAX_PIXELS = 65536


class Image:
    def __init__(self, ident, width, height):
        self.ident = ident
        self.width = width
        self.height = height
        self.cells = [UNSET] * (width * height)


class Store:
    def __init__(self):
        self.images = {}
        self.created = []
        self.history = []


def new_store():
    return Store()


def find_image(store, ident):
    if ident is None:
        return None
    return store.images.get(ident)


def has_image(store, ident):
    return ident is not None and ident in store.images


def create_image(store, ident, width, height):
    image = Image(ident, width, height)
    store.images[ident] = image
    store.created.append(ident)
    return image


def drop_image(store, ident):
    if ident in store.images:
        del store.images[ident]
    if ident in store.created:
        store.created.remove(ident)


def cell_index(image, x, y):
    return y * image.width + x


def in_bounds(image, x, y):
    if x < 0 or x >= image.width:
        return False
    if y < 0 or y >= image.height:
        return False
    return True


def filled_count(image):
    total = 0
    for value in image.cells:
        if value != UNSET:
            total += 1
    return total


def rect_cells(image, x0, y0, x1, y1):
    """Yield the flat indices of the inclusive rectangle, row major."""
    indices = []
    y = y0
    while y <= y1:
        base = y * image.width
        x = x0
        while x <= x1:
            indices.append(base + x)
            x += 1
        y += 1
    return indices


def valid_rect(image, x0, y0, x1, y1):
    if not in_bounds(image, x0, y0):
        return False
    if not in_bounds(image, x1, y1):
        return False
    if x0 > x1 or y0 > y1:
        return False
    return True
