"""Core entity container: plan items, capacity accounting and lookup helpers."""

MAX_ITEM_NAME = 24
MIN_CAPACITY = 1
MAX_CAPACITY = 100000


class Item:
    """One planned exercise with derived workload quantities."""

    def __init__(self, item_id, name, sets, reps, load):
        self.item_id = item_id
        self.name = name
        self.sets = sets
        self.reps = reps
        self.load = load

    def volume(self):
        return self.sets * self.reps

    def tonnage(self):
        return self.sets * self.reps * self.load

    def cost(self):
        return (self.sets * self.reps * (50 + self.load)) // 100

    def copy_payload(self):
        return {"name": self.name, "sets": self.sets, "reps": self.reps, "load": self.load}

    def render(self):
        return "ITEM %d %s %d %d %d %d" % (
            self.item_id,
            self.name,
            self.sets,
            self.reps,
            self.load,
            self.cost(),
        )


class Store:
    """Mutable planner state; identifiers are never reused within a session."""

    def __init__(self):
        self.ready = False
        self.athlete = ""
        self.sport = ""
        self.capacity = 0
        self.next_id = 1
        self.items = []

    def reset(self, athlete, sport, capacity):
        self.ready = True
        self.athlete = athlete
        self.sport = sport
        self.capacity = capacity
        self.next_id = 1
        self.items = []

    def find(self, item_id):
        for item in self.items:
            if item.item_id == item_id:
                return item
        return None

    def index_of(self, item_id):
        pos = 0
        while pos < len(self.items):
            if self.items[pos].item_id == item_id:
                return pos
            pos += 1
        return -1

    def insert(self, item):
        """Insert keeping the list ordered by ascending identifier."""
        pos = 0
        while pos < len(self.items) and self.items[pos].item_id < item.item_id:
            pos += 1
        self.items.insert(pos, item)
        if item.item_id >= self.next_id:
            self.next_id = item.item_id + 1

    def remove_at(self, pos):
        item = self.items[pos]
        del self.items[pos]
        return item

    def used_cost(self):
        total = 0
        for item in self.items:
            total += item.cost()
        return total
