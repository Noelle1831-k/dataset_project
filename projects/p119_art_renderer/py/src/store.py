"""Layer containers, deterministic pixel seeding and snapshot capture."""

from parser import clamp

MAX_LAYERS = 64
MAX_DIM = 64
MAX_PIXELS = 4096
MAX_HISTORY = 256
SEED_MOD = 2147483647
SEED_MUL = 48271
PALETTES = ("MONO", "SEPIA", "COOL", "WARM")


def id_seed(lid):
    seed = 7
    for ch in lid:
        seed = (seed * 131 + ord(ch)) % SEED_MOD
    return seed


def seed_pixels(lid, total, base, texture):
    amplitude = texture // 500
    seed = id_seed(lid)
    pixels = []
    for _ in range(total):
        seed = (seed * SEED_MUL) % SEED_MOD
        wave = (seed % 201) - 100
        delta = wave * amplitude
        if delta >= 0:
            delta = delta // 100
        else:
            delta = -((-delta) // 100)
        pixels.append(clamp(base + delta, 0, 255))
    return pixels


class Layer:
    def __init__(self, lid, w, h, base, texture, stroke):
        self.lid = lid
        self.w = w
        self.h = h
        self.base = base
        self.texture = texture
        self.stroke = stroke
        self.palette = "MONO"
        self.pixels = seed_pixels(lid, w * h, base, texture)
        self.edits = 0

    def count(self):
        return self.w * self.h

    def clone(self):
        copy = Layer.__new__(Layer)
        copy.lid = self.lid
        copy.w = self.w
        copy.h = self.h
        copy.base = self.base
        copy.texture = self.texture
        copy.stroke = self.stroke
        copy.palette = self.palette
        copy.pixels = list(self.pixels)
        copy.edits = self.edits
        return copy


class Store:
    def __init__(self):
        self.layers = {}
        self.history = []

    def get(self, lid):
        if lid not in self.layers:
            return None
        return self.layers[lid]

    def insert(self, layer):
        self.layers[layer.lid] = layer

    def drop(self, lid):
        if lid not in self.layers:
            return False
        del self.layers[lid]
        return True

    def size(self):
        return len(self.layers)

    def record(self, kind, lid, layer):
        entry = {"kind": kind, "lid": lid}
        entry["layer"] = layer.clone() if layer is not None else None
        self.history.append(entry)
        if len(self.history) > MAX_HISTORY:
            self.history.pop(0)
        return entry

    def restore(self, lid, layer):
        if layer is None:
            self.drop(lid)
        else:
            self.layers[lid] = layer.clone()

    def history_size(self):
        return len(self.history)
