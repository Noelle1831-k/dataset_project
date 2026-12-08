"""Frame and panorama entities, bounds, and shared integer helpers."""

EXPOSURE_MIN, EXPOSURE_MAX = 0, 10000
WIDTH_MIN, WIDTH_MAX = 1, 20000
ROTATION_MIN, ROTATION_MAX = -180, 180
OVERLAP_MIN, OVERLAP_MAX = 0, 100
TINT_MIN, TINT_MAX = -100, 100
MAX_FRAMES = 64
MAX_PROJECTS = 64
MAX_PLAN_FRAMES = 8
MODES = ("linear", "wide", "crop")
MODE_FACTOR = {"linear": 100, "wide": 120, "crop": 85}
MODE_BAND = {"linear": "STRIP", "wide": "WIDE", "crop": "CROP"}
GRADE_STEPS = ((8000, "PRISTINE"), (6000, "GOOD"), (3000, "FAIR"))


def in_range(value, low, high):
    """Inclusive bounds predicate."""
    return low <= value <= high


def clamp(value, low, high):
    """Clamp an integer into the closed interval."""
    if value < low:
        return low
    if value > high:
        return high
    return value


def floor_div(a, b):
    """Floor division that is identical for negative numerators."""
    if b <= 0:
        return 0
    if a >= 0:
        return a // b
    return -(((-a) + b - 1) // b)


def grade_for(quality):
    """Map a 0..10000 quality score onto a stable grade label."""
    for floor, name in GRADE_STEPS:
        if quality >= floor:
            return name
    return "POOR"


class Frame:
    """One source photograph and its deterministic alignment metadata."""

    def __init__(self, fid, width, height, exposure, rotation, overlap, tint):
        self.fid = fid
        self.width = width
        self.height = height
        self.exposure = exposure
        self.rotation = rotation
        self.overlap = overlap
        self.tint = tint

    def copy(self):
        """Detached copy used for journal snapshots."""
        return Frame(self.fid, self.width, self.height, self.exposure,
                     self.rotation, self.overlap, self.tint)


class Project:
    """A computed panorama plan together with its frame membership."""

    def __init__(self, pid, band, mode, width, height, pixels, quality, grade, frame_ids):
        self.pid = pid
        self.band = band
        self.mode = mode
        self.width = width
        self.height = height
        self.pixels = pixels
        self.quality = quality
        self.grade = grade
        self.frame_ids = list(frame_ids)

    def copy(self):
        """Deep copy preserving frame membership."""
        return Project(self.pid, self.band, self.mode, self.width, self.height,
                       self.pixels, self.quality, self.grade, self.frame_ids)
