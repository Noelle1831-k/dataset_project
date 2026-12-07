"""Core entity containers, capacity limits and primitive state edits."""

MAX_LAYERS = 32
MAX_ELEMS = 128
MAX_HISTORY = 64


class Layer:
    """One tiling layer: motif size, gap repeat, opacity and style."""

    def __init__(self, lid, style, color, size, opacity, repeat):
        self.id = lid
        self.style = style
        self.color = color
        self.size = size
        self.opacity = opacity
        self.repeat = repeat


class Elem:
    """Axis aligned occluding rectangle attached to a layer."""

    def __init__(self, eid, lid, x, y, w, h):
        self.id = eid
        self.layer = lid
        self.x = x
        self.y = y
        self.w = w
        self.h = h


class App:
    """Whole engine state: canvas, layers, elements and undo journal."""

    def __init__(self):
        self.w = 0
        self.h = 0
        self.active = False
        self.layers = []
        self.elems = []
        self.history = []

    def reset(self, w, h):
        self.w = w
        self.h = h
        self.active = True
        self.layers = []
        self.elems = []
        self.history = []

    def find_layer(self, lid):
        for i in range(len(self.layers)):
            if self.layers[i].id == lid:
                return i
        return -1

    def find_elem(self, eid):
        for i in range(len(self.elems)):
            if self.elems[i].id == eid:
                return i
        return -1

    def add_layer(self, layer):
        if len(self.layers) >= MAX_LAYERS:
            return False
        self.layers.append(layer)
        return True

    def add_elem(self, elem):
        if len(self.elems) >= MAX_ELEMS:
            return False
        self.elems.append(elem)
        return True

    def insert_elem(self, pos, elem):
        if pos < 0 or pos > len(self.elems):
            pos = len(self.elems)
        self.elems.insert(pos, elem)

    def insert_layer(self, pos, layer):
        if pos < 0 or pos > len(self.layers):
            pos = len(self.layers)
        self.layers.insert(pos, layer)

    def remove_elem(self, eid):
        idx = self.find_elem(eid)
        if idx < 0:
            return False
        del self.elems[idx]
        return True

    def remove_layer(self, lid):
        idx = self.find_layer(lid)
        if idx < 0:
            return -1
        removed = 0
        keep = []
        for elem in self.elems:
            if elem.layer == lid:
                removed += 1
            else:
                keep.append(elem)
        self.elems = keep
        del self.layers[idx]
        return removed


def new_app():
    return App()
