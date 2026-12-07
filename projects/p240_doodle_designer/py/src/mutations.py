"""State transitions that preserve layer and stroke invariants."""

from .store import MAX_LAYERS, MAX_STROKES, Layer, Stroke
from .history import remember


def add_layer(doodle, layer_id, name):
    if doodle.find_layer(layer_id) is not None:
        return "LAYER"
    if len(doodle.layers) >= MAX_LAYERS:
        return "RANGE"
    remember(doodle)
    doodle.layers.append(Layer(layer_id, name))
    return None


def move_layer(doodle, layer_id, position):
    index = doodle.layer_index(layer_id)
    if index < 0:
        return "LAYER"
    if position < 1 or position > len(doodle.layers):
        return "RANGE"
    remember(doodle)
    layer = doodle.layers.pop(index)
    doodle.layers.insert(position - 1, layer)
    return None


def drop_layer(doodle, layer_id):
    index = doodle.layer_index(layer_id)
    if index < 0:
        return "LAYER"
    remember(doodle)
    doodle.layers.pop(index)
    kept = []
    for stroke in doodle.strokes:
        if stroke.layer != layer_id:
            kept.append(stroke)
    doodle.strokes = kept
    return None


def draw_stroke(doodle, stroke_id, layer_id, x1, y1, x2, y2, width, opacity, color):
    if doodle.find_layer(layer_id) is None:
        return "LAYER"
    if x1 < 0 or x1 >= doodle.width or x2 < 0 or x2 >= doodle.width:
        return "RANGE"
    if y1 < 0 or y1 >= doodle.height or y2 < 0 or y2 >= doodle.height:
        return "RANGE"
    existing = doodle.find_stroke(stroke_id)
    if existing is None and len(doodle.strokes) >= MAX_STROKES:
        return "RANGE"
    remember(doodle)
    ink = (abs(x2 - x1) + 1) * (abs(y2 - y1) + 1) * width * opacity // 10000
    if existing is None:
        doodle.strokes.append(
            Stroke(stroke_id, layer_id, x1, y1, x2, y2, width, opacity, color, ink))
    else:
        existing.layer = layer_id
        existing.x1 = x1
        existing.y1 = y1
        existing.x2 = x2
        existing.y2 = y2
        existing.width = width
        existing.opacity = opacity
        existing.color = color
        existing.ink = ink
    return None


def erase_stroke(doodle, stroke_id):
    index = 0
    while index < len(doodle.strokes):
        if doodle.strokes[index].id == stroke_id:
            break
        index += 1
    if index == len(doodle.strokes):
        return "STROKE"
    remember(doodle)
    doodle.strokes.pop(index)
    return None
