"""Image entity, mask invariants, and derived editing states."""

from dataclasses import dataclass, field

MAX_SIDE = 1000
MAX_AREA = 1000000
MAX_COLOR = 0xFFFFFF
UNTOUCHED = "untouched"
EDITING = "editing"
READY = "ready"
REPLACE_MIN_BP = 2500


@dataclass
class Image:
    """A symbolic raster carrying a boolean erase mask and mutation journal."""

    image_id: str
    width: int
    height: int
    base_bg: int
    bg: int
    mask: list
    journal: list = field(default_factory=list)

    @property
    def area(self):
        """Total number of raster cells."""
        return self.width * self.height


def make_image(image_id, width, height, bg):
    """Build a checked image with a fully kept mask."""
    if width < 1 or height < 1 or width > MAX_SIDE or height > MAX_SIDE:
        raise ValueError("OUT_OF_BOUNDS")
    area = width * height
    if area > MAX_AREA or bg < 0 or bg > MAX_COLOR:
        raise ValueError("OUT_OF_BOUNDS")
    return Image(image_id, width, height, bg, bg, [0] * area)


def erased_count(image):
    """Count transparent cells in the mask."""
    total = 0
    for flag in image.mask:
        total += flag
    return total


def coverage_bp(image):
    """Exact non-negative basis-point coverage via floor division."""
    return erased_count(image) * 10000 // image.area


def state_of(image):
    """Classify coverage into the public editing-state vocabulary."""
    bp = coverage_bp(image)
    if bp == 0:
        return UNTOUCHED
    if bp == 10000:
        return READY
    return EDITING


def valid_rect(image, x, y, w, h):
    """Return True only for a positive, fully in-bounds rectangle."""
    return (
        x >= 0
        and y >= 0
        and w >= 1
        and h >= 1
        and x + w <= image.width
        and y + h <= image.height
    )
