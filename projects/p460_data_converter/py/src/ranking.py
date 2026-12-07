"""Deterministic multi-key ordering and non-mutating top-K selection."""
import functools

import history
from parser import parse_index, valid_name
from store import find_col, find_ds


def compare_cells(raw_a, raw_b, ctype, desc):
    """Total order on cells: NULLs last, then typed value, direction-aware."""
    null_a = raw_a == "NULL"
    null_b = raw_b == "NULL"
    if null_a or null_b:
        if null_a and null_b:
            return 0
        return 1 if null_a else -1
    if ctype == "str":
        if raw_a == raw_b:
            return 0
        less = raw_a < raw_b
    else:
        val_a = int(raw_a)
        val_b = int(raw_b)
        if val_a == val_b:
            return 0
        less = val_a < val_b
    if desc:
        less = not less
    return -1 if less else 1


def order_rows(ds, cidx, desc):
    """Stable order: primary cell key, tie-break ascending row index."""
    col = ds["cols"][cidx]

    def compare_rows(left, right):
        res = compare_cells(ds["rows"][left]["cells"][cidx], ds["rows"][right]["cells"][cidx], col["type"], desc)
        if res != 0:
            return res
        return -1 if left < right else (1 if left > right else 0)

    indices = list(range(len(ds["rows"])))
    indices.sort(key=functools.cmp_to_key(compare_rows))
    return indices


def parse_order(tok):
    if tok == "asc":
        return False
    if tok == "desc":
        return True
    return None


def join_indices(indices):
    if not indices:
        return "-"
    return ",".join(str(i) for i in indices)


def cmd_sort(store, args):
    if len(args) != 3:
        return "ERR SYNTAX"
    name, cname, order = args[0], args[1], args[2]
    if not valid_name(name):
        return "ERR BAD_NAME"
    ds = find_ds(store, name)
    if ds is None:
        return "ERR NO_DS"
    cidx = find_col(ds, cname)
    if cidx < 0:
        return "ERR NO_COL"
    desc = parse_order(order)
    if desc is None:
        return "ERR BAD_ARG"
    indices = order_rows(ds, cidx, desc)
    history.push(store)
    ds["rows"] = [ds["rows"][i] for i in indices]
    return "OK SORT {} {} {} {}".format(name, cname, order, join_indices(indices))


def cmd_top(store, args):
    if len(args) != 4:
        return "ERR SYNTAX"
    name, cname, ktok, order = args[0], args[1], args[2], args[3]
    if not valid_name(name):
        return "ERR BAD_NAME"
    limit = parse_index(ktok)
    if limit is None:
        return "ERR BAD_ARG"
    ds = find_ds(store, name)
    if ds is None:
        return "ERR NO_DS"
    cidx = find_col(ds, cname)
    if cidx < 0:
        return "ERR NO_COL"
    desc = parse_order(order)
    if desc is None:
        return "ERR BAD_ARG"
    indices = order_rows(ds, cidx, desc)[:limit]
    return "OK TOP {} {} {} {} {}".format(name, cname, limit, len(indices), join_indices(indices))
