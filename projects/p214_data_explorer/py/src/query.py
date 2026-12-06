"""Read-only exploration: predicate filtering, ordered scans, table listing."""

from parser import ERR_ARITY, ERR_BAD_ARG, ERR_BAD_INT, ERR_BAD_NAME, ERR_BAD_OP
from parser import ERR_NO_COL, ERR_NO_TABLE, ERR_SYNTAX, fail, parse_int

FILTER_OPS = ("eq", "ne", "lt", "le", "gt", "ge")


def match_op(value, op, target):
    """Evaluate one comparison operator against a row value."""
    if op == "eq":
        return value == target
    if op == "ne":
        return value != target
    if op == "lt":
        return value < target
    if op == "le":
        return value <= target
    if op == "gt":
        return value > target
    if op == "ge":
        return value >= target
    return False


def print_row(rid, values):
    parts = ["ROW", str(rid)]
    for value in values:
        parts.append(str(value))
    print(" ".join(parts))


def filter_ids(table, idx, op, target):
    matched = []
    for rid in table.row_ids():
        value = table.rows[rid][idx]
        if match_op(value, op, target):
            matched.append(rid)
    return matched


def handle_filter(store, hist, args):
    if len(args) != 4:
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
    op = args[2]
    if op not in FILTER_OPS:
        fail(ERR_BAD_OP)
        return
    target = parse_int(args[3])
    if target is None:
        fail(ERR_BAD_INT)
        return
    ids = filter_ids(table, idx, op, target)
    count = 0
    for rid in ids:
        print_row(rid, table.rows[rid])
        count += 1
    print("END " + str(count))


def handle_sort(store, hist, args):
    from ranking import ranked_ids

    if len(args) != 4:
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
    mode = args[2]
    if mode != "asc" and mode != "desc":
        fail(ERR_BAD_ARG)
        return
    limit = parse_int(args[3])
    if limit is None or limit < 0:
        fail(ERR_BAD_ARG)
        return
    ids = ranked_ids(table, idx, mode == "desc")
    count = 0
    for rid in ids:
        if count >= limit:
            break
        print_row(rid, table.rows[rid])
        count += 1
    print("END " + str(count))


def handle_tables(store, hist, args):
    if len(args) != 0:
        fail(ERR_SYNTAX)
        return
    names = store.table_names()
    count = 0
    for name in names:
        table = store.tables[name]
        print("TABLE " + name + " " + str(table.row_count()) + " " + str(len(table.cols)))
        count += 1
    print("END " + str(count))
