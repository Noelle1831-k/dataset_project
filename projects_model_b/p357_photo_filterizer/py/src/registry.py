"""Indexed repository for photo entities and aggregate counters."""


class PhotoRegistry:
    """Primary id index plus insertion-order and edit counters."""

    def __init__(self):
        self.photos = {}
        self.insertion_order = []
        self.load_count = 0
        self.edit_count = 0
        self.rollback_count = 0

    def add(self, photo):
        """Insert a photo; duplicate identifiers are rejected."""
        if photo.photo_id in self.photos:
            return False
        self.photos[photo.photo_id] = photo
        self.insertion_order.append(photo.photo_id)
        self.load_count += 1
        return True

    def get(self, photo_id):
        """Look up a photo, returning None when it is absent."""
        return self.photos.get(photo_id)

    def require(self, photo_id):
        """Look up a photo or signal a domain-level absence."""
        photo = self.photos.get(photo_id)
        if photo is None:
            from domain import DomainError

            raise DomainError("NOT_FOUND", "photo not found")
        return photo

    def ordered(self):
        """Return photos in stable insertion order."""
        return [self.photos[key] for key in self.insertion_order]

    def all(self):
        """Return the live photo collection."""
        return list(self.photos.values())

    def mark_edit(self):
        """Count a successful apply or update operation."""
        self.edit_count += 1

    def mark_rollback(self):
        """Count a successful history restoration."""
        self.rollback_count += 1

    def size(self):
        """Return the number of registered photos."""
        return len(self.photos)

    def filter_counts(self):
        """Count current photos by their active filter name."""
        counts = {}
        for photo in self.photos.values():
            counts[photo.filter_name] = counts.get(photo.filter_name, 0) + 1
        return counts

    def total_pixels(self):
        """Sum the source pixel counts across the registry."""
        total = 0
        for photo in self.photos.values():
            total += photo.pixels
        return total
