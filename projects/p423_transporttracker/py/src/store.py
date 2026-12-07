"""Active vehicle storage, snapshots, and capacity management."""

MAX_VEHICLES = 200
MODES = ("bus", "train", "taxi")


def make_vehicle(identifier, mode, line, capacity, xpos, ypos, fare):
    return {
        "id": identifier,
        "mode": mode,
        "line": line,
        "capacity": capacity,
        "x": xpos,
        "y": ypos,
        "fare": fare,
    }


class Store:
    def __init__(self):
        self.items = {}

    def count(self):
        return len(self.items)

    def is_full(self):
        return len(self.items) >= MAX_VEHICLES

    def get(self, identifier):
        return self.items.get(identifier)

    def contains(self, identifier):
        return identifier in self.items

    def add(self, vehicle):
        if self.is_full() or vehicle["id"] in self.items:
            return False
        self.items[vehicle["id"]] = dict(vehicle)
        return True

    def replace(self, vehicle):
        if vehicle["id"] not in self.items:
            return False
        self.items[vehicle["id"]] = dict(vehicle)
        return True

    def remove(self, identifier):
        if identifier not in self.items:
            return None
        removed = self.items.pop(identifier)
        return dict(removed)

    def all_items(self):
        return [dict(value) for value in self.items.values()]

    def sorted_items(self):
        return sorted(self.all_items(), key=lambda vehicle: vehicle["id"])
