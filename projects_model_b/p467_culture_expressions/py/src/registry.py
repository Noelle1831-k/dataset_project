"""Indexed repository for expression entities."""

LIMIT = 300


class Registry:
    def __init__(self):
        self.items = {}

    def size(self):
        return len(self.items)

    def get(self, ident):
        return self.items.get(ident)

    def contains(self, ident):
        return ident in self.items

    def add(self, expr):
        if expr.ident in self.items or len(self.items) >= LIMIT:
            return False
        self.items[expr.ident] = expr
        return True

    def replace(self, expr):
        if expr.ident not in self.items:
            return False
        self.items[expr.ident] = expr
        return True

    def remove(self, ident):
        if ident not in self.items:
            return None
        return self.items.pop(ident)

    def snapshot(self):
        return [item.copy() for item in self.items.values()]

    def restore(self, snapshot):
        self.items = {item.ident: item.copy() for item in snapshot}

    def ordered(self):
        return [self.items[key] for key in sorted(self.items)]
