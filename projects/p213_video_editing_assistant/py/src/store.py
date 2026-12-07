"""Clip entity storage, copies, and bounded insertion."""

CAPACITY = 2048


class Store:
    def __init__(self, capacity=CAPACITY):
        self.capacity = capacity
        self.items = {}

    def count(self):
        return len(self.items)

    def contains(self, item_id):
        return item_id in self.items

    def find(self, item_id):
        return self.items.get(item_id)

    def insert(self, item):
        if len(self.items) >= self.capacity:
            return False
        self.items[item["id"]] = item
        return True

    def replace(self, item):
        self.items[item["id"]] = item

    def remove(self, item_id):
        if item_id not in self.items:
            return None
        return self.items.pop(item_id)


def make_item(item_id, duration_ms, quality, cuts):
    return {
        "id": item_id,
        "duration_ms": duration_ms,
        "quality": quality,
        "cuts": cuts,
        "cut_ms": 0,
        "transition_ms": 500,
        "boost": 0,
        "edits": 0,
    }


def copy_item(item):
    if item is None:
        return None
    return dict(item)


def clamp(value, low, high):
    if value < low:
        return low
    if value > high:
        return high
    return value
