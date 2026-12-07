"""Filtering, ordered scans, and stroke formatting queries."""

from .parser import color_text


def stroke_line(stroke):
    return (f"STROKE {stroke.id} layer={stroke.layer} x1={stroke.x1} "
            f"y1={stroke.y1} x2={stroke.x2} y2={stroke.y2} "
            f"width={stroke.width} opacity={stroke.opacity} "
            f"color={color_text(stroke.color)} ink={stroke.ink}")


def get_stroke(doodle, stroke_id):
    stroke = doodle.find_stroke(stroke_id)
    if stroke is None:
        return ["ERR STROKE"]
    return [stroke_line(stroke)]


def layer_view(doodle, layer_id):
    index = doodle.layer_index(layer_id)
    if index < 0:
        return ["ERR LAYER"]
    layer = doodle.layers[index]
    lines = [f"LAYER {layer.id} {layer.name} {index + 1}"]
    selected = [stroke for stroke in doodle.strokes if stroke.layer == layer_id]
    selected.sort(key=lambda stroke: stroke.id)
    for stroke in selected:
        lines.append(stroke_line(stroke))
    return lines


def list_view(doodle):
    lines = [f"LAYERS {len(doodle.layers)}"]
    index = 0
    positions = {}
    while index < len(doodle.layers):
        layer = doodle.layers[index]
        positions[layer.id] = index
        lines.append(f"L {layer.id} {index + 1} {layer.name}")
        index += 1
    lines.append(f"STROKES {len(doodle.strokes)}")
    ordered = sorted(doodle.strokes, key=lambda s: (positions.get(s.layer, 9999), s.id))
    for stroke in ordered:
        lines.append(stroke_line(stroke))
    return lines
