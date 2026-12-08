"""State transitions for deterministic image enhancement operations."""

from domain import Image, clamp, trunc_div


def adjust_pixels(image, brightness, contrast):
    """Shift brightness and stretch contrast around mid-gray."""
    pixels = []
    for value in image.px:
        shifted = value + brightness + trunc_div((value - 128) * contrast, 100)
        pixels.append(clamp(shifted))
    return Image(image.id, image.w, image.h, pixels)


def filter_pixels(image, name):
    """Apply one of the fixed tonal filters."""
    pixels = []
    for value in image.px:
        if name == "invert":
            result = 255 - value
        elif name == "solarize":
            result = 255 - value if value >= 128 else value
        elif name == "posterize":
            result = (value // 32) * 32
        else:
            result = 255 if value >= 128 else 0
        pixels.append(clamp(result))
    return Image(image.id, image.w, image.h, pixels)


def crop_image(image, x, y, width, height):
    """Copy an in-bounds rectangular region."""
    pixels = []
    for row in range(y, y + height):
        base = row * image.w
        pixels.extend(image.px[base + x:base + x + width])
    return Image(image.id, width, height, pixels)


def resize_image(image, width, height):
    """Nearest-neighbour resample without floating point."""
    pixels = []
    for y in range(height):
        source_y = (y * image.h) // height
        for x in range(width):
            source_x = (x * image.w) // width
            pixels.append(image.px[source_y * image.w + source_x])
    return Image(image.id, width, height, pixels)


def apply_mode(image, mode, args):
    """Dispatch a validated transform mode and return a new image."""
    if mode == "adjust":
        return adjust_pixels(image, args[0], args[1])
    if mode == "filter":
        return filter_pixels(image, args[0])
    if mode == "crop":
        return crop_image(image, args[0], args[1], args[2], args[3])
    if mode == "resize":
        return resize_image(image, args[0], args[1])
    raise ValueError("mode")
