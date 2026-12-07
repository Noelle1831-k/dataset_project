"""State transitions: create, append, delete and undo dispatch."""

from parser import (
    ERR_ARG, ERR_EMPTY, ERR_EXISTS, ERR_FULL, ERR_LIMIT, ERR_NO_DS, ERR_RANGE,
    ERR_SYNTAX, parse_coord, parse_positive, valid_name,
)
from store import MAX_DATASETS, MAX_POINTS
import history


def handle_create(store, hist, toks):
    if len(toks) != 3:
        return ERR_SYNTAX
    ds_id = toks[1]
    name = toks[2]
    if not valid_name(ds_id) or not valid_name(name):
        return ERR_ARG
    if store.get(ds_id) is not None:
        return ERR_EXISTS
    if store.at_limit():
        return ERR_LIMIT
    store.create(ds_id, name)
    hist.push(history.make_record(history.CREATE, ds_id))
    return "OK " + ds_id


def handle_add(store, hist, toks):
    if len(toks) != 4:
        return ERR_SYNTAX
    ds_id = toks[1]
    item = store.get(ds_id)
    if item is None:
        return ERR_NO_DS
    x = parse_coord(toks[2])
    y = parse_coord(toks[3])
    if x is None or y is None:
        return ERR_ARG
    if item.size() >= MAX_POINTS:
        return ERR_FULL
    item.append(x, y)
    hist.push(history.make_record(history.ADD, ds_id))
    return "OK %d" % item.size()


def handle_del(store, hist, toks):
    if len(toks) != 3:
        return ERR_SYNTAX
    ds_id = toks[1]
    item = store.get(ds_id)
    if item is None:
        return ERR_NO_DS
    idx = parse_positive(toks[2], 1, MAX_POINTS)
    if idx is None:
        return ERR_ARG
    if idx > item.size():
        return ERR_RANGE
    pos = idx - 1
    x = item.xs[pos]
    y = item.ys[pos]
    del item.xs[pos]
    del item.ys[pos]
    hist.push(history.make_record(history.DEL, ds_id, pos, x, y))
    return "OK %d" % item.size()


def handle_undo(store, hist, toks):
    if len(toks) != 1:
        return ERR_SYNTAX
    record = hist.pop()
    if record is None:
        return ERR_EMPTY
    return history.apply_undo(store, record)
