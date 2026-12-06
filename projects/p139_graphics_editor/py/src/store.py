"""Layer container, identifier index and state initialization."""

from parser import valid_id, parse_range, MAX_DIM


class Layer:
    """One symbolic raster layer with integer metadata only."""

    def __init__(self, ident, w, h):
        self.id = ident
        self.w = w
        self.h = h
        self.bright = 0
        self.contrast = 0
        self.pixels = w * h
        self.rev = 1
        self.parent = "-"
        self.tag = "-"
        self.font = 12
        self.shape = "-"
        self.angle = 0

    def area(self):
        return self.w * self.h

    def clone(self):
        copy = Layer(self.id, self.w, self.h)
        copy.bright = self.bright
        copy.contrast = self.contrast
        copy.pixels = self.pixels
        copy.rev = self.rev
        copy.parent = self.parent
        copy.tag = self.tag
        copy.font = self.font
        copy.shape = self.shape
        copy.angle = self.angle
        return copy

    def snapshot(self):
        """Flat integer tuple used by the undo history stack."""
        return (
            self.id, self.w, self.h, self.bright, self.contrast, self.pixels,
            self.rev, self.parent, self.tag, self.font, self.shape, self.angle,
        )

    @staticmethod
    def restore(rec):
        layer = Layer(rec[0], rec[1], rec[2])
        layer.bright = rec[3]
        layer.contrast = rec[4]
        layer.pixels = rec[5]
        layer.rev = rec[6]
        layer.parent = rec[7]
        layer.tag = rec[8]
        layer.font = rec[9]
        layer.shape = rec[10]
        layer.angle = rec[11]
        return layer


class Store:
    """Ordered layer registry with an id -> Layer index."""

    def __init__(self):
        self.layers = {}
        self.order = []

    def count(self):
        return len(self.order)

    def reset(self):
        self.layers = {}
        self.order = []

    def get(self, ident):
        if ident not in self.layers:
            return None
        return self.layers[ident]

    def has(self, ident):
        return ident in self.layers

    def add(self, layer):
        if layer.id in self.layers:
            return False
        self.layers[layer.id] = layer
        self.order.append(layer.id)
        return True

    def remove(self, ident):
        if ident not in self.layers:
            return False
        del self.layers[ident]
        keep = []
        for key in self.order:
            if key != ident:
                keep.append(key)
        self.order = keep
        return True

    def all(self):
        out = []
        for key in self.order:
            if key in self.layers:
                out.append(self.layers[key])
        return out

    def sorted_all(self):
        return sorted(self.all(), key=lambda layer: layer.id)

    def capture(self):
        """Capture a full store snapshot as a list of flat layer tuples."""
        rec = []
        for layer in self.all():
            rec.append(layer.snapshot())
        return rec

    def restore(self, rec):
        """Rebuild the store from a previously captured snapshot."""
        self.reset()
        for item in rec:
            self.add(Layer.restore(item))

    def clone_layer(self, ident):
        layer = self.get(ident)
        if layer is None:
            return None
        return layer.clone()


def build_layer(ident, w_tok, h_tok):
    """Validate constructor operands. Returns (layer, error_code)."""
    if not valid_id(ident):
        return None, "BADID"
    w = parse_range(w_tok, 1, MAX_DIM)
    h = parse_range(h_tok, 1, MAX_DIM)
    if w is None or h is None:
        return None, "RANGE"
    return Layer(ident, w, h), None


def prefix_match(value, prefix):
    """Literal prefix test that never raises on short strings."""
    if prefix == "-":
        return True
    n = len(prefix)
    if n > len(value):
        return False
    return value[:n] == prefix
