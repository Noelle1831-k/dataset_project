"""Deterministic multi-key ordering and top-K selection."""

from parser import ERR_ARITY, ERR_BAD_ARG, ERR_NO_COL, ERR_NO_TABLE, ERR_SYNTAX
from parser import fail, parse_int


def value_of(table, rid, idx):
    return table.rows[rid][idx]


def sort_key(table, rid, idx, descending):
    """Primary value key then ascending row id as the stable tie-break."""
    value = value_of(table, rid, idx)
    primary = -value if descending else value
    return (primary, rid)


def ranked_ids(table, idx, descending):
    ids = table.row_ids()
    ids.sort(key=lambda rid: sort_key(table, rid, idx, descending))
    return ids


def top_k(table, idx, k):
    """Return (id, value) pairs ordered by value desc, id asc, limited to k."""
    ordered = ranked_ids(table, idx, True)
    picked = []
    for rid in ordered:
        if len(picked) >= k:
            break
        picked.append((rid, value_of(table, rid, idx)))
    return picked


def handle_top(store, hist, args):
    if len(args) != 3:
        fail(ERR_SYNTAX)
        return
    table = store.table(args[0])
    if table is None:
        fail(ERR_NO_TABLE)
        return
    idx = table.col_index(args[1])
    if idx < 0:
        fail(ERR_NO_COL)
        return
    k = parse_int(args[2])
    if k is None or k < 0:
        fail(ERR_BAD_ARG)
        return
    picked = top_k(table, idx, k)
    shown = 0
    for rid, value in picked:
        print("TOP " + str(rid) + " " + str(value))
        shown += 1
    print("END " + str(shown))
