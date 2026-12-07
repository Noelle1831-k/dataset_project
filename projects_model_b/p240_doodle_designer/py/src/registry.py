"""Indexed layer repository and aggregate counters."""

from domain import MAX_LAYERS


class Registry:
    """Owns every live layer and exposes simple indexed access."""

    def __init__(self):
        self.layers = {}

    def get(self, layer_id):
        return self.layers.get(layer_id)

    def has(self, layer_id):
        return layer_id in self.layers

    def add(self, layer):
        if len(self.layers) >= MAX_LAYERS:
            return False
        self.layers[layer.layer_id] = layer
        return True

    def remove(self, layer_id):
        if layer_id in self.layers:
            del self.layers[layer_id]

    def restore(self, layer):
        self.layers[layer.layer_id] = layer

    def count(self):
        return len(self.layers)

    def next_z(self):
        largest = -1
        for layer in self.layers.values():
            if layer.z > largest:
                largest = layer.z
        return largest + 1

    def ordered(self):
        return sorted(self.layers.values(), key=lambda layer: (layer.z, layer.layer_id))

    def totals(self):
        strokes = 0
        erases = 0
        coverage = 0
        for layer in self.layers.values():
            strokes += layer.strokes
            erases += layer.erases
            coverage += layer.coverage
        return strokes, erases, coverage
