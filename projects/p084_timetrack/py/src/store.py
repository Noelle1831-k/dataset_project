"""Core activity store: containers, lookup and capacity invariants."""

MAX_ENTRIES = 4096


class Entry:
    """One tracked activity with a stable identifier."""

    __slots__ = ("entry_id", "category", "minutes")

    def __init__(self, entry_id, category, minutes):
        self.entry_id = entry_id
        self.category = category
        self.minutes = minutes


class Store:
    """Dictionary-backed store keyed by unique activity ID."""

    def __init__(self):
        self.items = {}

    def find(self, entry_id):
        return self.items.get(entry_id)

    def contains(self, entry_id):
        return entry_id in self.items

    def count(self):
        return len(self.items)

    def put(self, entry_id, category, minutes):
        if entry_id not in self.items and len(self.items) >= MAX_ENTRIES:
            return False
        self.items[entry_id] = Entry(entry_id, category, minutes)
        return True

    def remove(self, entry_id):
        if entry_id in self.items:
            del self.items[entry_id]
            return True
        return False

    def entries_by_id(self):
        return sorted(self.items.values(), key=lambda entry: entry.entry_id)

    def categories(self):
        names = set()
        for entry in self.items.values():
            names.add(entry.category)
        return sorted(names)

    def total_minutes(self):
        total = 0
        for entry in self.items.values():
            total += entry.minutes
        return total
