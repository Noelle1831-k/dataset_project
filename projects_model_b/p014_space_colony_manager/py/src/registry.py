"""Indexed facility repository and aggregate counters."""
from domain import Structure, BASE_CAPACITY


class Registry:
    """Stores structures in id order and offers lookup helpers."""

    def __init__(self):
        self.items = []
        self.next_id = 1

    def reset(self):
        self.items = []
        self.next_id = 1

    def add(self, kind, level=1):
        item = Structure(self.next_id, kind, level)
        self.next_id += 1
        self.items.append(item)
        return item

    def get(self, label):
        if not label or label[0].upper() != "S":
            return None
        digits = label[1:]
        if not digits.isdigit():
            return None
        ident = int(digits)
        for item in self.items:
            if item.id == ident:
                return item
        return None

    def count_kind(self, kind):
        total = 0
        for item in self.items:
            if item.kind == kind:
                total += 1
        return total

    def capacity(self):
        total = BASE_CAPACITY
        for item in self.items:
            if item.kind == "hab":
                total += 8 * item.level
        return total

    def snapshot(self):
        return [{"id": i.id, "kind": i.kind, "level": i.level}
                for i in self.items]

    def restore(self, rows):
        self.items = [Structure(row["id"], row["kind"], row["level"])
                      for row in rows]
        self.next_id = max([i.id for i in self.items], default=0) + 1
