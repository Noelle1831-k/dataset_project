"""State-changing thumbnail commands and their validation guards."""

from parser import parse_uint, parse_color, parse_kind, parse_filter, parse_label
from store import (
    MAX_LAYERS, build_asset, build_layer, find_index, get_asset,
    has_capacity, remove_asset_at,
)
import history


def apply_tone(channels, name):
    r, g, b = channels
    if name == "grayscale":
        lum = (299 * r + 587 * g + 114 * b) // 1000
        return [lum, lum, lum]
    if name == "warm":
        return [min(255, r + 20), min(255, g + 8), max(0, b - 16)]
    if name == "cool":
        return [max(0, r - 12), min(255, g + 6), min(255, b + 20)]
    if name == "bright":
        return [min(255, r + 18), min(255, g + 18), min(255, b + 18)]
    if name == "contrast":
        out = []
        for value in (r, g, b):
            delta = value - 128
            if delta >= 0:
                out.append(max(0, min(255, 128 + (delta * 115) // 100)))
            else:
                out.append(max(0, min(255, 128 - ((-delta) * 115) // 100)))
        return out
    return [min(255, r + 14), max(0, g - 6), max(0, b - 12)]


def cmd_create(state, tokens):
    if len(tokens) != 5:
        return "ERR SYNTAX"
    from parser import valid_id
    asset_id = tokens[1]
    if not valid_id(asset_id):
        return "ERR ID"
    width = parse_uint(tokens[2], 1, 256)
    height = parse_uint(tokens[3], 1, 256)
    if width is None or height is None:
        return "ERR RANGE"
    color = parse_color(tokens[4])
    if color is None:
        return "ERR COLOR"
    if find_index(state, asset_id) >= 0:
        return "ERR DUP"
    if not has_capacity(state):
        return "ERR LIMIT"
    history.record_state(state)
    state["assets"].append(build_asset(asset_id, width, height, color))
    return "CREATED {}".format(asset_id)


def cmd_add(state, tokens):
    if len(tokens) < 8 or len(tokens) > 9:
        return "ERR SYNTAX"
    asset_id = tokens[1]
    asset = get_asset(state, asset_id)
    if asset is None:
        return "ERR NOTFOUND"
    kind = parse_kind(tokens[2])
    if kind is None:
        return "ERR TYPE"
    coords = []
    for text in tokens[3:7]:
        value = parse_uint(text, 0, 256)
        if value is None:
            return "ERR RANGE"
        coords.append(value)
    x, y, w, h = coords
    if w < 1 or h < 1 or x + w > asset["width"] or y + h > asset["height"]:
        return "ERR BOUNDS"
    color = parse_color(tokens[7])
    if color is None:
        return "ERR COLOR"
    label = None
    if kind == "text":
        if len(tokens) != 9:
            return "ERR SYNTAX"
        label = parse_label(tokens[8])
        if label is None:
            return "ERR SYNTAX"
    elif len(tokens) == 9:
        return "ERR SYNTAX"
    if len(asset["layers"]) >= MAX_LAYERS:
        return "ERR LIMIT"
    history.record_state(state)
    index = len(asset["layers"])
    asset["layers"].append(build_layer(kind, x, y, w, h, color, label))
    return "ADDED {} {}".format(asset_id, index)


def cmd_filter(state, tokens):
    if len(tokens) != 3:
        return "ERR SYNTAX"
    asset = get_asset(state, tokens[1])
    if asset is None:
        return "ERR NOTFOUND"
    name = parse_filter(tokens[2])
    if name is None:
        return "ERR TYPE"
    history.record_state(state)
    asset["bg"] = apply_tone(asset["bg"], name)
    for layer in asset["layers"]:
        layer["color"] = apply_tone(layer["color"], name)
    asset["filters"] += 1
    return "FILTERED {} {}".format(asset["id"], name)


def cmd_remove(state, tokens):
    if len(tokens) < 2 or len(tokens) > 3:
        return "ERR SYNTAX"
    asset = get_asset(state, tokens[1])
    if asset is None:
        return "ERR NOTFOUND"
    if len(tokens) == 2:
        history.record_state(state)
        index = find_index(state, asset["id"])
        remove_asset_at(state, index)
        return "DROPPED {}".format(asset["id"])
    index = parse_uint(tokens[2], 0, MAX_LAYERS - 1)
    if index is None:
        return "ERR RANGE"
    if index >= len(asset["layers"]):
        return "ERR INDEX"
    history.record_state(state)
    asset["layers"].pop(index)
    return "REMOVED {} {}".format(asset["id"], index)
