"""Photo entities, filter constants and integer invariants."""

FILTERS = ("none", "bw", "sepia", "vintage", "artistic")
EDIT_FILTERS = ("bw", "sepia", "vintage", "artistic")
MIN_PIXELS = 1
MAX_PIXELS = 1000000
MIN_INTENSITY = 0
MAX_INTENSITY = 100
HIGH_INTENSITY = 90


class DomainError(Exception):
    """A domain rule rejected an otherwise well-formed request."""

    def __init__(self, code, message="domain rule"):
        super().__init__(message)
        self.code = code


class Photo:
    """A photo record carrying a filter, intensity and revision count."""

    __slots__ = ("photo_id", "pixels", "filter_name", "intensity", "revisions")

    def __init__(self, photo_id, pixels):
        self.photo_id = photo_id
        self.pixels = pixels
        self.filter_name = "none"
        self.intensity = 0
        self.revisions = 0

    def score(self):
        """Return the deterministic non-negative ranking score."""
        return self.pixels // 100 + self.intensity * 7 + self.revisions * 3

    def snapshot(self):
        """Capture the rollback-relevant fields as a plain tuple."""
        return (self.filter_name, self.intensity, self.revisions)

    def restore(self, snap):
        """Restore a tuple previously produced by snapshot()."""
        self.filter_name, self.intensity, self.revisions = snap

    def touch(self, filter_name, intensity):
        """Apply a valid edit and increment the revision counter."""
        self.filter_name = filter_name
        self.intensity = intensity
        self.revisions += 1


def build_photo(photo_id, pixels):
    """Create a fresh, unedited photo entity."""
    if pixels < MIN_PIXELS or pixels > MAX_PIXELS:
        raise DomainError("RANGE", "pixels outside domain")
    return Photo(photo_id, pixels)


def decode_filter(name):
    """Return a valid edit-filter name or raise a policy error."""
    if name not in EDIT_FILTERS:
        raise DomainError("ARG", "unknown filter")
    return name


def validate_apply(photo, filter_name, intensity):
    """Check filter support and the pixel-count policy before editing."""
    if filter_name == "artistic" and photo.pixels < 10000:
        raise DomainError("POLICY", "artistic needs 10000 pixels")
    if intensity < MIN_INTENSITY or intensity > MAX_INTENSITY:
        raise DomainError("RANGE", "intensity outside domain")
    return True


def validate_update(photo, intensity):
    """An update is legal only after a filter has been applied."""
    if photo.filter_name == "none":
        raise DomainError("POLICY", "update requires a filter")
    if intensity < MIN_INTENSITY or intensity > MAX_INTENSITY:
        raise DomainError("RANGE", "intensity outside domain")
    return True


def edit_photo(photo, filter_name, intensity):
    """Mutate a validated photo and report whether the alert is active."""
    photo.touch(filter_name, intensity)
    return intensity >= HIGH_INTENSITY
