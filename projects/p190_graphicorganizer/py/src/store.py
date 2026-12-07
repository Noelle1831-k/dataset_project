"""In-memory element storage and deterministic indexing."""


class Store:
    """Owns the mutable element map for one engine session."""

    def __init__(self):
        self.items = {}

    def count(self):
        return len(self.items)

    def has(self, ident):
        return ident in self.items

    def get(self, ident):
        return self.items.get(ident)

    def put(self, item):
        self.items[item["id"]] = dict(item)

    def remove(self, ident):
        if ident in self.items:
            del self.items[ident]

    def snapshot(self):
        """Return an independent copy suitable for undo replay."""
        return {key: dict(value) for key, value in self.items.items()}

    def restore(self, snapshot):
        self.items = {key: dict(value) for key, value in snapshot.items()}

    def ordered(self):
        """Canonical layer/id order used by listing and overlap scans."""
        return sorted(self.items.values(), key=lambda item: (item["layer"], item["id"]))

    def layers(self):
        """Map each occupied layer to its element count."""
        counts = {}
        for item in self.items.values():
            key = item["layer"]
            counts[key] = counts.get(key, 0) + 1
        return counts

    def area(self, item):
        return item["w"] * item["h"]
