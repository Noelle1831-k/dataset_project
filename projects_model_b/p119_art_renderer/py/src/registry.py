"""Indexed layer repository with lookup, insert and live counters."""


class Registry:
    """Dict-backed layer index; insertion order is irrelevant to ranking."""

    def __init__(self):
        self.layers = {}
        self.seq = 0

    def next_seq(self):
        """Monotonic layer sequence number used in CREATE output."""
        self.seq += 1
        return self.seq

    def add(self, layer):
        if layer.id in self.layers:
            return False
        self.layers[layer.id] = layer
        return True

    def find(self, key):
        return self.layers.get(key, None)

    def drop(self, key):
        return self.layers.pop(key, None)

    def count(self):
        return len(self.layers)

    def live_layers(self):
        return [layer for layer in self.layers.values() if layer.is_live()]

    def live_count(self):
        total = 0
        for layer in self.layers.values():
            if layer.is_live():
                total += 1
        return total
