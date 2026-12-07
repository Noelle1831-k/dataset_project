"""State transitions: create, update and delete swatches with journalling."""

from parser import parse_int, parse_name, parse_token_id, parse_field, in_range
from store import make_item, can_add
from ranking import score_of


ERR_SYNTAX = "ERR SYNTAX"
ERR_ARG = "ERR ARG"
ERR_DUP = "ERR DUP_ID"
ERR_MISS = "ERR NOT_FOUND"
ERR_CAP = "ERR CAPACITY"


def add_item(store, args):
    if len(args) != 5:
        return [ERR_SYNTAX]
    item_id = parse_token_id(args[0])
    if item_id is None:
        return [ERR_ARG]
    hue = parse_int(args[1])
    sat = parse_int(args[2])
    bri = parse_int(args[3])
    if not in_range(hue, 0, 359):
        return [ERR_ARG]
    if not in_range(sat, 0, 1000) or not in_range(bri, 0, 1000):
        return [ERR_ARG]
    if store.has(item_id):
        return [ERR_DUP]
    if not can_add(store):
        return [ERR_CAP]
    name = parse_name(args[4])
    if name is None:
        return [ERR_ARG]
    item = make_item(item_id, hue, sat, bri, name)
    store.insert(item)
    store.push_history({"op": "ADD", "id": item_id, "prev": None, "next": dict(item)})
    return ["OK ADD %s %d" % (item_id, score_of(item))]


def set_item(store, args):
    if len(args) != 3:
        return [ERR_SYNTAX]
    item_id = parse_token_id(args[0])
    if item_id is None:
        return [ERR_ARG]
    field = parse_field(args[1])
    if field is None:
        return [ERR_ARG]
    item = store.get(item_id)
    if item is None:
        return [ERR_MISS]
    prev = dict(item)
    if field == "name":
        name = parse_name(args[2])
        if name is None:
            return [ERR_ARG]
        item["name"] = name
        text_value = name
    else:
        value = parse_int(args[2])
        limit = 359 if field == "hue" else 1000
        if not in_range(value, 0, limit):
            return [ERR_ARG]
        item[field] = value
        text_value = str(value)
    store.push_history({"op": "SET", "id": item_id, "prev": prev, "next": dict(item)})
    return ["OK SET %s %s %s %d" % (item_id, field, text_value, score_of(item))]


def del_item(store, args):
    if len(args) != 1:
        return [ERR_SYNTAX]
    item_id = parse_token_id(args[0])
    if item_id is None:
        return [ERR_ARG]
    if not store.has(item_id):
        return [ERR_MISS]
    removed = store.remove(item_id)
    store.push_history({"op": "DEL", "id": item_id, "prev": dict(removed), "next": None})
    return ["OK DEL %s" % item_id]
