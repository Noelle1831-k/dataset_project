"""Indexed layer repository and aggregate counters."""
import domain

CAPACITY = 512


class Repository:
    """Ordered-by-id repository with copyable snapshots."""

    def __init__(self):
        self.items = {}

    def add(self, shape):
        if shape.id in self.items:
            return False
        if len(self.items) >= CAPACITY:
            return False
        self.items[shape.id] = shape
        return True

    def find(self, shape_id):
        return self.items.get(shape_id)

    def remove(self, shape_id):
        if shape_id not in self.items:
            return False
        del self.items[shape_id]
        return True

    def all_shapes(self):
        return [self.items[key] for key in sorted(self.items)]

    def snapshot(self):
        return {key: domain.clone(value) for key, value in self.items.items()}

    def restore(self, state):
        self.items = {key: domain.clone(value) for key, value in state.items()}

    def counters(self):
        total_area = 0
        total_fill = 0
        for shape in self.items.values():
            total_area += shape.area
            total_fill += shape.fill
        return (len(self.items), total_area, total_fill)
