"""Entity containers and invariant-checked state initialization."""

MAX_LAYERS = 128
MAX_STROKES = 1024
MAX_HISTORY = 64


class Layer:
    def __init__(self, layer_id, name):
        self.id = layer_id
        self.name = name


class Stroke:
    def __init__(self, stroke_id, layer_id, x1, y1, x2, y2, width, opacity, color, ink):
        self.id = stroke_id
        self.layer = layer_id
        self.x1 = x1
        self.y1 = y1
        self.x2 = x2
        self.y2 = y2
        self.width = width
        self.opacity = opacity
        self.color = color
        self.ink = ink


class Doodle:
    def __init__(self, width=0, height=0):
        self.width = width
        self.height = height
        self.layers = []
        self.strokes = []
        self.history = []

    def reset(self):
        self.layers = []
        self.strokes = []
        self.history = []

    def layer_index(self, layer_id):
        index = 0
        while index < len(self.layers):
            if self.layers[index].id == layer_id:
                return index
            index += 1
        return -1

    def find_layer(self, layer_id):
        index = self.layer_index(layer_id)
        if index < 0:
            return None
        return self.layers[index]

    def find_stroke(self, stroke_id):
        index = 0
        while index < len(self.strokes):
            if self.strokes[index].id == stroke_id:
                return self.strokes[index]
            index += 1
        return None

    def snapshot(self):
        layers = []
        for layer in self.layers:
            layers.append(Layer(layer.id, layer.name))
        strokes = []
        for stroke in self.strokes:
            strokes.append(Stroke(
                stroke.id, stroke.layer, stroke.x1, stroke.y1, stroke.x2,
                stroke.y2, stroke.width, stroke.opacity, stroke.color, stroke.ink))
        return (self.width, self.height, layers, strokes)

    def restore(self, snap):
        self.width, self.height, layers, strokes = snap
        self.layers = layers
        self.strokes = strokes
