"""SHOW command: point lookup and filtered ascending listing."""

from parser import parse_int
from store import effective_size, tile_area


def format_item(tile):
    outer_w, outer_h = effective_size(tile)
    area = outer_w * outer_h
    return "ITEM {} {} {} {} {} {} {} {} {} {}".format(
        tile["id"], tile["x"], tile["y"], tile["w"], tile["h"],
        tile["rot"], tile["border"], outer_w, outer_h, area)


def show_one(store, tokens):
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
    return format_item(tile)


def show_all(store, tokens):
    if not store.has_canvas():
        return "ERR NO_CANVAS"
    if len(tokens) not in (2, 3):
        return "ERR ARG"
    minimum = 0
    if len(tokens) == 3:
        minimum = parse_int(tokens[2])
        if minimum is None:
            return "ERR ARG"
        if minimum < 0 or minimum > 1000000000:
            return "ERR RANGE"
    selected = []
    for tile in store.all_tiles():
        area = tile_area(tile)
        if area >= minimum:
            selected.append((area, tile))
    lines = ["LIST {}".format(len(selected))]
    for area, tile in selected:
        lines.append(format_item(tile))
    return "\n".join(lines)


def show(store, tokens):
    if len(tokens) < 2:
        return "ERR ARG"
    if tokens[1] == "ALL":
        return show_all(store, tokens)
    return show_one(store, tokens)
