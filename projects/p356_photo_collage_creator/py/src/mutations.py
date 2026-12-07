"""State transitions for RESET, PLACE and REMOVE."""

from parser import parse_int
from store import effective_size, footprint


def _read_ints(tokens, positions):
    values = {}
    for position in positions:
        value = parse_int(tokens[position])
        if value is None:
            return None
        values[position] = value
    return values


def reset(store, history, tokens):
    if len(tokens) != 4:
        return "ERR ARG"
    values = _read_ints(tokens, (1, 2, 3))
    if values is None:
        return "ERR ARG"
    width = values[1]
    height = values[2]
    background = values[3]
    if width < 1 or width > 100000:
        return "ERR RANGE"
    if height < 1 or height > 100000:
        return "ERR RANGE"
    if background < 0 or background > 16777215:
        return "ERR RANGE"
    history.clear()
    store.reset(width, height, background)
    return "OK RESET {} {} {}".format(width, height, background)


def place(store, history, tokens):
    if not store.has_canvas():
        return "ERR NO_CANVAS"
    if len(tokens) != 8:
        return "ERR ARG"
    values = _read_ints(tokens, range(1, 8))
    if values is None:
        return "ERR ARG"
    tile_id = values[1]
    x = values[2]
    y = values[3]
    width = values[4]
    height = values[5]
    rotation = values[6]
    border = values[7]
    if tile_id < 1 or tile_id > 999999:
        return "ERR RANGE"
    if x < 0 or x > 100000 or y < 0 or y > 100000:
        return "ERR RANGE"
    if width < 1 or width > 20000 or height < 1 or height > 20000:
        return "ERR RANGE"
    if rotation < 0 or rotation > 359 or rotation % 90 != 0:
        return "ERR RANGE"
    if border < 0 or border > 64:
        return "ERR RANGE"
    tile = {
        "id": tile_id,
        "x": x,
        "y": y,
        "w": width,
        "h": height,
        "rot": rotation,
        "border": border,
    }
    outer_w, outer_h = effective_size(tile)
    if x + outer_w > store.width or y + outer_h > store.height:
        return "ERR BOUNDS"
    previous = store.get(tile_id)
    if previous is None:
        if store.count() >= 256:
            return "ERR CAPACITY"
        history.record_place_new(tile_id, previous)
        store.insert(tile)
        return "OK PLACE {} NEW".format(tile_id)
    history.record_place_update(tile_id, previous)
    store.replace(tile)
    return "OK PLACE {} UPDATE".format(tile_id)


def remove(store, history, tokens):
    if not store.has_canvas():
        return "ERR NO_CANVAS"
    if len(tokens) != 2:
        return "ERR ARG"
    raw_id = parse_int(tokens[1])
    if raw_id is None:
        return "ERR ARG"
    if raw_id < 1 or raw_id > 999999:
        return "ERR RANGE"
    tile = store.get(raw_id)
    if tile is None:
        return "ERR NOT_FOUND"
    history.record_remove(raw_id, tile)
    store.erase(raw_id)
    return "OK REMOVE {}".format(raw_id)


def bounds_of(store, tile):
    left, top, right, bottom = footprint(tile)
    return left, top, right, bottom, store.width, store.height
