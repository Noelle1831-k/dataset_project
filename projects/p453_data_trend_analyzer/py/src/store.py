"""In-memory series container with stable indexing and capacity rules."""

MAX_SERIES = 512
MAX_POINTS = 4096


class Series:
    def __init__(self, ident, name, values):
        self.id = ident
        self.name = name
        self.values = list(values)

    def latest(self):
        return self.values[-1]

    def length(self):
        return len(self.values)


class Store:
    def __init__(self):
        self.items = {}

    def find(self, ident):
        return self.items.get(ident)

    def create(self, ident, name, values):
        if ident in self.items or len(self.items) >= MAX_SERIES:
            return None
        series = Series(ident, name, values)
        self.items[ident] = series
        return series

    def detach(self, ident):
        return self.items.pop(ident, None)

    def restore(self, series):
        if len(self.items) >= MAX_SERIES or series.id in self.items:
            return False
        self.items[series.id] = series
        return True

    def total_points(self):
        return sum(series.length() for series in self.items.values())

    def ordered(self):
        return [self.items[key] for key in sorted(self.items)]
