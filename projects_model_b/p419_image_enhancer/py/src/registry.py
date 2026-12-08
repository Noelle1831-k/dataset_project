"""Indexed image repository with lookup and aggregate counters."""


class Registry:
    """Dictionary-backed collection preserving deterministic id lookup."""

    def __init__(self):
        self.items = {}

    def count(self):
        """Return the number of live images."""
        return len(self.items)

    def has(self, image_id):
        """Check membership without raising."""
        return image_id in self.items

    def get(self, image_id):
        """Look up an image or return None."""
        return self.items.get(image_id)

    def put(self, image):
        """Insert or replace an image under its identifier."""
        self.items[image.id] = image

    def add(self, image):
        """Insert a new image, rejecting an existing key."""
        if image.id in self.items:
            return False
        self.items[image.id] = image
        return True

    def all_images(self):
        """Return live images in insertion-independent id order."""
        return [self.items[key] for key in sorted(self.items)]
