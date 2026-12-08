"""Insertion-ordered repository for symbolic images."""


class Registry:
    """Indexed image storage with duplicate protection."""

    def __init__(self):
        self._images = {}
        self._order = []

    def add(self, image):
        """Insert an image, returning False when its id already exists."""
        if image.image_id in self._images:
            return False
        self._images[image.image_id] = image
        self._order.append(image.image_id)
        return True

    def find(self, image_id):
        """Look up an image by exact id."""
        return self._images.get(image_id)

    def all(self):
        """Return images in creation order."""
        return [self._images[key] for key in self._order]

    def count(self):
        """Number of registered images."""
        return len(self._order)
