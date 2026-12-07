"""Indexed repository for active photo entities."""
from domain import MAX_PHOTOS
from lexer import LexError


class Repository:
    """A small deterministic id-indexed photo collection."""

    def __init__(self):
        self.photos = {}

    def has(self, photo_id):
        """Return whether an active photo id is registered."""
        return photo_id in self.photos

    def get(self, photo_id):
        """Look up a photo or return None."""
        return self.photos.get(photo_id)

    def require(self, photo_id):
        """Look up a photo and translate absence into NOT_FOUND."""
        photo = self.photos.get(photo_id)
        if photo is None:
            raise LexError("NOT_FOUND")
        return photo

    def put(self, photo):
        """Insert or replace a complete photo entity."""
        if photo.photo_id not in self.photos and len(self.photos) >= MAX_PHOTOS:
            raise LexError("LIMIT")
        self.photos[photo.photo_id] = photo

    def remove(self, photo_id):
        """Drop an active photo, if present."""
        self.photos.pop(photo_id, None)

    def active(self):
        """Return photos in stable id order for reporting."""
        return [self.photos[key] for key in sorted(self.photos)]

    def size(self):
        """Count active photo entities."""
        return len(self.photos)
