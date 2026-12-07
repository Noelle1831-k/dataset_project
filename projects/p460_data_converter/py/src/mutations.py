"""Mutating command handlers: datasets, columns, rows and cells."""
import history
from parser import coerce_cell, parse_index, valid_format, valid_name, valid_type
from store import (
    MAX_COLS,
    MAX_DS,
    MAX_ROWS,
    add_col,
    add_row,
    count_ds,
    create_ds,
    delete_row,
    find_col,
    find_ds,
    set_cell,
)


def cmd_ds(store, args):
    if len(args) != 2:
        return "ERR SYNTAX"
    name, fmt = args[0], args[1]
    if not valid_name(name):
        return "ERR BAD_NAME"
    if not valid_format(fmt):
        return "ERR BAD_FORMAT"
    if find_ds(store, name) is not None:
        return "ERR EXISTS"
    if count_ds(store) >= MAX_DS:
        return "ERR LIMIT"
    history.push(store)
    create_ds(store, name, fmt)
    return "OK DS {} {}".format(name, fmt)


def cmd_col(store, args):
    if len(args) != 3:
        return "ERR SYNTAX"
    name, cname, ctype = args[0], args[1], args[2]
    if not valid_name(name) or not valid_name(cname):
        return "ERR BAD_NAME"
    if not valid_type(ctype):
        return "ERR BAD_TYPE"
    ds = find_ds(store, name)
    if ds is None:
        return "ERR NO_DS"
    if find_col(ds, cname) >= 0:
        return "ERR DUP_COL"
    if len(ds["cols"]) >= MAX_COLS:
        return "ERR LIMIT"
    history.push(store)
    add_col(ds, cname, ctype)
    return "OK COL {} {} {} {}".format(name, cname, ctype, len(ds["cols"]))


def cmd_row(store, args):
    if len(args) < 1:
        return "ERR SYNTAX"
    name = args[0]
    if not valid_name(name):
        return "ERR BAD_NAME"
    ds = find_ds(store, name)
    if ds is None:
        return "ERR NO_DS"
    if not ds["cols"]:
        return "ERR EMPTY"
    if len(args) - 1 != len(ds["cols"]):
        return "ERR ARITY"
    cells = []
    for raw, col in zip(args[1:], ds["cols"]):
        value = coerce_cell(raw, col["type"])
        if value is None:
            return "ERR BAD_VALUE"
        cells.append(value)
    if len(ds["rows"]) >= MAX_ROWS:
        return "ERR LIMIT"
    history.push(store)
    ridx = add_row(ds, cells)
    return "OK ROW {} {}".format(name, ridx)


def cmd_set(store, args):
    if len(args) != 4:
        return "ERR SYNTAX"
    name, cname, raw = args[0], args[2], args[3]
    if not valid_name(name):
        return "ERR BAD_NAME"
    ridx = parse_index(args[1])
    if ridx is None:
        return "ERR SYNTAX"
    ds = find_ds(store, name)
    if ds is None:
        return "ERR NO_DS"
    cidx = find_col(ds, cname)
    if cidx < 0:
        return "ERR NO_COL"
    if ridx >= len(ds["rows"]):
        return "ERR NO_ROW"
    value = coerce_cell(raw, ds["cols"][cidx]["type"])
    if value is None:
        return "ERR BAD_VALUE"
    history.push(store)
    set_cell(ds, ridx, cidx, value)
    return "OK SET {} {} {}".format(name, ridx, cname)


def cmd_delrow(store, args):
    if len(args) != 2:
        return "ERR SYNTAX"
    name = args[0]
    if not valid_name(name):
        return "ERR BAD_NAME"
    ridx = parse_index(args[1])
    if ridx is None:
        return "ERR SYNTAX"
    ds = find_ds(store, name)
    if ds is None:
        return "ERR NO_DS"
    if ridx >= len(ds["rows"]):
        return "ERR NO_ROW"
    history.push(store)
    left = delete_row(ds, ridx)
    return "OK DELROW {} {} {}".format(name, ridx, left)
