"""Indexed photo repository and aggregate counters."""
MAX_PHOTOS = 200


class Repository:
    """Identity-keyed photo store with deterministic iteration helpers."""

    def __init__(self):
        self._photos = {}

    def count(self):
        return len(self._photos)

    def get(self, photo_id):
        return self._photos.get(photo_id)

    def add(self, photo):
        if photo.photo_id in self._photos or len(self._photos) >= MAX_PHOTOS:
            return False
        self._photos[photo.photo_id] = photo
        return True

    def replace(self, photo):
        if photo.photo_id not in self._photos:
            return False
        self._photos[photo.photo_id] = photo
        return True

    def all(self):
        return [self._photos[key] for key in sorted(self._photos)]

    def style_counts(self):
        counts = {style: 0 for style in ("color", "blur", "gradient")}
        for photo in self._photos.values():
            counts[photo.bg_style] += 1
        return counts

    def total_mask_px(self):
        total = 0
        for photo in self._photos.values():
            total += photo.mask_px
        return total
