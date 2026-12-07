"""Variable container with deterministic indexing used by every command."""

from parser import is_name, LIMIT


class Store:
    """Ordered name -> integer map plus mutation bookkeeping."""

    def __init__(self):
        self.values = {}
        self.revision = 0

    def has(self, name):
        return name in self.values

    def get(self, name):
        return self.values.get(name)

    def put(self, name, value):
        """Insert or overwrite a variable, bumping the revision counter."""
        if not is_name(name):
            return False
        if value > LIMIT or value < -LIMIT:
            return False
        self.values[name] = value
        self.revision += 1
        return True

    def remove(self, name):
        if name not in self.values:
            return False
        del self.values[name]
        self.revision += 1
        return True

    def count(self):
        return len(self.values)

    def names(self):
        """Names sorted ascending, giving stable iteration for reports."""
        return sorted(self.values.keys())

    def items(self):
        out = []
        for name in self.names():
            out.append((name, self.values[name]))
        return out

    def total(self):
        acc = 0
        for name in self.names():
            acc += self.values[name]
        return acc
