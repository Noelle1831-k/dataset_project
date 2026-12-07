"""Image document entities, constants, bounds checks, and checksum updates."""
from dataclasses import dataclass

HASH_MOD = 1000000007
MAX_DIM = 4096
MAX_TEXT = 200
MAX_SHAPES = 100
FILTER_CODES = {"NONE": 0, "GRAY": 1, "SEPIA": 2, "BLUR": 3, "SHARPEN": 4}
SHAPE_FACTORS = {"RECT": 1, "CIRCLE": 1, "TRIANGLE": 1, "LINE": 1}
EDIT_CODES = {
    "CROP": 1, "RESIZE": 2, "ROTATE": 3, "BRIGHT": 4,
    "CONTRAST": 5, "FILTER": 6, "TEXT": 7, "SHAPE": 8,
}


@dataclass
class Image:
    id: str
    width: int
    height: int
    bg: int
    bright: int
    contrast: int
    rotation: int
    filter_name: str
    texts: int
    textlen: int
    shapes: int
    area: int
    revision: int
    checksum: int
    active: bool


def in_range(value, low, high):
    """Inclusive integer bounds test shared by validators."""
    return value is not None and low <= value <= high


def valid_filter(name):
    """Validate a filter keyword."""
    return name in FILTER_CODES


def valid_shape(kind):
    """Validate a shape keyword."""
    return kind in SHAPE_FACTORS


def checksum_seed(width, height, background):
    """Compute the immutable creation checksum for a new document."""
    return (width * 100003 + height * 100019 + background * 1009 + 17) % HASH_MOD


def new_image(image_id, width, height, background):
    """Build a revision-zero active image document."""
    return Image(image_id, width, height, background, 0, 0, 0, "NONE",
                 0, 0, 0, 0, 0, checksum_seed(width, height, background), True)


def clone_image(image):
    """Copy all mutable fields for a journal snapshot."""
    return Image(image.id, image.width, image.height, image.bg, image.bright,
                 image.contrast, image.rotation, image.filter_name, image.texts,
                 image.textlen, image.shapes, image.area, image.revision,
                 image.checksum, image.active)


def ink(image):
    """Return deterministic covered-ink units."""
    return image.textlen * 10 + image.area


def stamp(image, operation, first=0, second=0):
    """Advance revision and mix an operation into the rolling checksum."""
    image.revision += 1
    mixed = image.checksum * 131 + EDIT_CODES[operation] * 1009
    mixed += abs(first) * 17 + abs(second) * 13 + image.revision * 37
    image.checksum = mixed % HASH_MOD


def state_name(image):
    """Canonical state label used by summaries and filters."""
    return "active" if image.active else "removed"
