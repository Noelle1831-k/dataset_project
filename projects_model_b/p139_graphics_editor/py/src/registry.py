"""Indexed repository of image documents and lightweight aggregate accessors."""
from domain import clone_image, state_name


class Registry:
    """Dictionary-backed store keyed by stable image id."""

    def __init__(self):
        self.items = {}

    def contains(self, image_id):
        return image_id in self.items

    def create(self, image):
        if image.id in self.items:
            return False
        self.items[image.id] = image
        return True

    def get(self, image_id):
        return self.items.get(image_id)

    def replace(self, image):
        self.items[image.id] = image

    def all_items(self):
        return [self.items[key] for key in sorted(self.items)]

    def active_items(self):
        return [self.items[key] for key in sorted(self.items)
                if self.items[key].active]

    def counts(self):
        total = len(self.items)
        active = sum(1 for image in self.items.values() if image.active)
        return total, active

    def filter_counts(self):
        counts = {}
        for image in self.items.values():
            counts[image.filter_name] = counts.get(image.filter_name, 0) + 1
        return counts

    def summary(self):
        total, active = self.counts()
        return total, active, total - active


def row_values(image):
    """Return the compact projection shared by search and rank renderers."""
    return (image.id, image.width, image.height, image.revision, image.texts,
            image.shapes, image.area, state_name(image))


def active_ids(registry):
    """Sorted active identifiers, useful for deterministic scans."""
    return [image.id for image in registry.active_items()]


def replace_snapshot(registry, snapshot):
    """Install a journal snapshot as the current repository record."""
    registry.replace(clone_image(snapshot))
