"""Swatch container, capacity limits and mutation journal."""

MAX_ITEMS = 64
MAX_HISTORY = 256

FIELD_DEFAULTS = {"hue": 0, "sat": 500, "bri": 500}


class Store:
    def __init__(self):
        self.items = {}
        self.history = []

    def count(self):
        return len(self.items)

    def has(self, item_id):
        return item_id in self.items

    def get(self, item_id):
        return self.items.get(item_id)

    def insert(self, item):
        self.items[item["id"]] = item

    def remove(self, item_id):
        if item_id in self.items:
            return self.items.pop(item_id)
        return None

    def push_history(self, record):
        if len(self.history) >= MAX_HISTORY:
            return False
        self.history.append(record)
        return True

    def pop_history(self):
        if not self.history:
            return None
        return self.history.pop()

    def history_len(self):
        return len(self.history)

    def sorted_ids(self):
        return sorted(self.items.keys())


def make_item(item_id, hue, sat, bri, name):
    return {"id": item_id, "hue": hue, "sat": sat, "bri": bri, "name": name}


def can_add(store):
    return len(store.items) < MAX_ITEMS
