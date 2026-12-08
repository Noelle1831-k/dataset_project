"""Grayscale image entities and deterministic pixel primitives."""

MIN_DIM = 1
MAX_DIM = 64
MAX_SEED = 64


class Image:
    """A compact grayscale canvas with an ASCII identifier."""

    def __init__(self, image_id, width, height, pixels):
        self.id = image_id
        self.w = width
        self.h = height
        self.px = pixels


def clamp(value, low=0, high=255):
    """Clamp an integer into the byte range."""
    if value < low:
        return low
    if value > high:
        return high
    return value


def trunc_div(a, b):
    """Divide a non-zero-denominator integer toward zero."""
    if a >= 0:
        return a // b
    return -((-a) // b)


def generate_pixels(width, height, seed):
    """Create the deterministic seed pattern for a new canvas."""
    pixels = []
    for y in range(height):
        for x in range(width):
            value = (seed * 37 + y * 53 + x * 71 + x * y * 13) & 255
            pixels.append(value)
    return pixels


def build_image(image_id, width, height, seed):
    """Validate dimensions and construct a fresh deterministic image."""
    if width < MIN_DIM or width > MAX_DIM or height < MIN_DIM or height > MAX_DIM:
        raise ValueError("dimension")
    if seed < 0 or seed > MAX_SEED:
        raise ValueError("seed")
    return Image(image_id, width, height, generate_pixels(width, height, seed))


def clone_image(image):
    """Return a deep-enough copy suitable for a journal snapshot."""
    return Image(image.id, image.w, image.h, list(image.px))


def pixel_checksum(image):
    """Weighted integer checksum used by summaries and ranking."""
    total = 0
    for index, value in enumerate(image.px):
        total += value * ((index % 11) + 1)
    return total
