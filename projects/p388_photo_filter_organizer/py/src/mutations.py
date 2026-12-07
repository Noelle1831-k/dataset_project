"""State transitions for create, update, delete, and batch strength edits."""

from parser import parse_int, parse_tags, valid_token, within_range
from store import MAX_FILTERS, add_filter, find_filter, make_filter, remove_filter
from history import history_push


def add_command(store, history, args):
    if len(args) not in (5, 6):
        return "ERR ARGS"
    fid = parse_int(args[0])
    if fid is None:
        return "ERR NUM"
    if fid <= 0:
        return "ERR RANGE"
    name, category, tag_text = args[1], args[2], args[3]
    if not valid_token(name, 32) or not valid_token(category, 24):
        return "ERR TOKEN"
    tags, err = parse_tags(tag_text)
    if err is not None:
        return err
    strength = parse_int(args[4])
    if strength is None:
        return "ERR NUM"
    if not within_range(strength, 0, 100):
        return "ERR RANGE"
    favorite = 0
    if len(args) == 6:
        favorite = parse_int(args[5])
        if favorite is None:
            return "ERR NUM"
        if favorite not in (0, 1):
            return "ERR RANGE"
    if find_filter(store, fid) is not None:
        return "ERR DUP_ID"
    if len(store) >= MAX_FILTERS:
        return "ERR CAPACITY"
    history_push(history, store)
    add_filter(store, make_filter(fid, name, category, tags, strength, favorite))
    return "OK ADD %d" % fid


def update_command(store, history, args):
    if len(args) != 3:
        return "ERR ARGS"
    fid = parse_int(args[0])
    if fid is None:
        return "ERR NUM"
    if fid <= 0:
        return "ERR RANGE"
    item = find_filter(store, fid)
    if item is None:
        return "ERR NOT_FOUND"
    field, value = args[1], args[2]
    if field in ("name", "category"):
        limit = 32 if field == "name" else 24
        if not valid_token(value, limit):
            return "ERR TOKEN"
        new_value = value
    elif field == "tags":
        new_value, err = parse_tags(value)
        if err is not None:
            return err
    elif field == "strength":
        new_value = parse_int(value)
        if new_value is None:
            return "ERR NUM"
        if not within_range(new_value, 0, 100):
            return "ERR RANGE"
    elif field == "favorite":
        new_value = parse_int(value)
        if new_value is None:
            return "ERR NUM"
        if new_value not in (0, 1):
            return "ERR RANGE"
    else:
        return "ERR FIELD"
    history_push(history, store)
    item[field] = new_value
    return "OK UPDATE %d %s" % (fid, field)


def delete_command(store, history, args):
    if len(args) != 1:
        return "ERR ARGS"
    fid = parse_int(args[0])
    if fid is None:
        return "ERR NUM"
    if fid <= 0:
        return "ERR RANGE"
    if find_filter(store, fid) is None:
        return "ERR NOT_FOUND"
    history_push(history, store)
    remove_filter(store, fid)
    return "OK DELETE %d" % fid


def batch_command(store, history, args):
    if len(args) != 2:
        return "ERR ARGS"
    category, delta_text = args[0], args[1]
    if category != "*" and not valid_token(category, 24):
        return "ERR TOKEN"
    delta = parse_int(delta_text)
    if delta is None:
        return "ERR NUM"
    if not within_range(delta, -100, 100):
        return "ERR RANGE"
    affected = 0
    for item in store:
        if category == "*" or item["category"] == category:
            affected += 1
    if affected == 0:
        return "OK BATCH 0"
    history_push(history, store)
    for item in store:
        if category != "*" and item["category"] != category:
            continue
        value = item["strength"] + delta
        item["strength"] = max(0, min(100, value))
    return "OK BATCH %d" % affected
