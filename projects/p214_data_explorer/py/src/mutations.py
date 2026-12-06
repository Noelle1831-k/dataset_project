"""State transitions for datasets: create, insert, update, delete."""

from parser import (
    ERR_ARITY,
    ERR_BAD_INT,
    ERR_BAD_NAME,
    ERR_NO_COL,
    ERR_NO_ROW,
    ERR_NO_TABLE,
    ERR_ROW_EXISTS,
    ERR_SYNTAX,
    ERR_TABLE_EXISTS,
    ERR_TABLE_LIMIT,
    MAX_COLS,
    fail,
    parse_cols,
    parse_int,
    valid_name,
)
from store import MAX_TABLES, Table


def handle_create(store, hist, args):
    if len(args) != 2:
        fail(ERR_SYNTAX)
        return
    name = args[0]
    if not valid_name(name):
        fail(ERR_BAD_NAME)
        return
    cols, col_err = parse_cols(args[1])
    if col_err is not None:
        fail(col_err)
        return
    if store.table(name) is not None:
        fail(ERR_TABLE_EXISTS)
        return
    if len(store.tables) >= MAX_TABLES:
        fail(ERR_TABLE_LIMIT)
        return
    hist.record(store, "CREATE " + name)
    store.add_table(Table(name, cols))
    print("OK CREATED " + name + " " + str(len(cols)))


def handle_insert(store, hist, args):
    if len(args) != 3:
        fail(ERR_SYNTAX)
        return
    table = store.table(args[0])
    if table is None:
        fail(ERR_NO_TABLE)
        return
    rid = parse_int(args[1])
    if rid is None or rid < 0:
        fail(ERR_BAD_INT)
        return
    cells = args[2].split(",")
    if len(cells) != len(table.cols):
        fail(ERR_ARITY)
        return
    values = []
    for cell in cells:
        value = parse_int(cell)
        if value is None:
            fail(ERR_BAD_INT)
            return
        values.append(value)
    if rid in table.rows:
        fail(ERR_ROW_EXISTS)
        return
    hist.record(store, "INSERT " + table.name)
    table.add_row(rid, values)
    print("OK INSERTED " + table.name + " " + str(rid))


def handle_update(store, hist, args):
    if len(args) != 4:
        fail(ERR_SYNTAX)
        return
    table = store.table(args[0])
    if table is None:
        fail(ERR_NO_TABLE)
        return
    rid = parse_int(args[1])
    if rid is None or rid < 0:
        fail(ERR_BAD_INT)
        return
    if rid not in table.rows:
        fail(ERR_NO_ROW)
        return
    idx = table.col_index(args[2])
    if idx < 0:
        fail(ERR_NO_COL)
        return
    value = parse_int(args[3])
    if value is None:
        fail(ERR_BAD_INT)
        return
    hist.record(store, "UPDATE " + table.name)
    table.rows[rid][idx] = value
    print("OK UPDATED " + table.name + " " + str(rid))


def handle_delete(store, hist, args):
    if len(args) != 2:
        fail(ERR_SYNTAX)
        return
    table = store.table(args[0])
    if table is None:
        fail(ERR_NO_TABLE)
        return
    rid = parse_int(args[1])
    if rid is None or rid < 0:
        fail(ERR_BAD_INT)
        return
    if rid not in table.rows:
        fail(ERR_NO_ROW)
        return
    hist.record(store, "DELETE " + table.name)
    del table.rows[rid]
    print("OK DELETED " + table.name + " " + str(rid))
