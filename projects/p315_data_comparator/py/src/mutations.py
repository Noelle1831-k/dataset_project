"""Create, insert, update and delete state transitions with undo snapshots."""

from parser import (
    MAX_COLS, MAX_ROWS, MAX_SETS, INT_MIN, INT_MAX,
    is_name, parse_int, parse_count,
)
from store import get_set, create_set, add_row, set_cell, del_row, get_row


def cmd_create(store, hist, args):
    if len(args) != 2:
        return "ARGS", None
    name = args[0]
    if not is_name(name):
        return "ARGS", None
    cols = parse_int(args[1])
    if cols is None:
        return "ARGS", None
    if cols < 1 or cols > MAX_COLS:
        return "RANGE", None
    if name in store.sets:
        return "DUP", None
    if len(store.sets) >= MAX_SETS:
        return "LIMIT", None
    hist.push(store)
    create_set(store, name, cols)
    return None, {"name": name, "cols": cols}


def cmd_add(store, hist, args):
    if len(args) < 3:
        return "ARGS", None
    ds = get_set(store, args[0])
    if ds is None:
        return "NOENT", None
    row_id = parse_int(args[1])
    if row_id is None:
        return "ARGS", None
    if row_id < 1 or row_id > 1000000:
        return "RANGE", None
    if len(args) != 2 + ds.cols:
        return "ARITY", None
    values = []
    for tok in args[2:]:
        val = parse_int(tok)
        if val is None:
            return "ARGS", None
        if val < INT_MIN or val > INT_MAX:
            return "RANGE", None
        values.append(val)
    if get_row(ds, row_id) is not None:
        return "DUPROW", None
    if len(ds.rows) >= MAX_ROWS:
        return "LIMIT", None
    hist.push(store)
    add_row(ds, row_id, values)
    return None, {"name": ds.name, "row": row_id}


def cmd_set(store, hist, args):
    if len(args) != 4:
        return "ARGS", None
    ds = get_set(store, args[0])
    if ds is None:
        return "NOENT", None
    row_id = parse_int(args[1])
    if row_id is None:
        return "ARGS", None
    if get_row(ds, row_id) is None:
        return "NOROW", None
    raw_col = parse_int(args[2])
    if raw_col is None:
        return "ARGS", None
    if raw_col < 1 or raw_col > ds.cols:
        return "RANGE", None
    val = parse_int(args[3])
    if val is None:
        return "ARGS", None
    if val < INT_MIN or val > INT_MAX:
        return "RANGE", None
    hist.push(store)
    set_cell(ds, row_id, raw_col, val)
    return None, {"name": ds.name, "row": row_id, "col": raw_col, "val": val}


def cmd_del(store, hist, args):
    if len(args) != 2:
        return "ARGS", None
    ds = get_set(store, args[0])
    if ds is None:
        return "NOENT", None
    row_id = parse_int(args[1])
    if row_id is None:
        return "ARGS", None
    if get_row(ds, row_id) is None:
        return "NOROW", None
    hist.push(store)
    del_row(ds, row_id)
    return None, {"name": ds.name, "row": row_id}


def cmd_undo(store, hist, args):
    if len(args) > 1:
        return "ARGS", None
    count = 1
    if len(args) == 1:
        count = parse_count(args[0])
        if count is None:
            return "RANGE", None
    if count > hist.depth():
        return "EMPTY", None
    before = hist.depth()
    restored = hist.undo(store, count)
    store.sets = restored.sets
    store.seq = restored.seq
    return None, {"n": before - hist.depth(), "depth": hist.depth()}
