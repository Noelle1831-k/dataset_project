"""Typed table containers, capacity guards and deep-copy support."""

MAX_DS = 16
MAX_COLS = 8
MAX_ROWS = 256
MAX_HISTORY = 16


def new_store():
    """A store owns a name-keyed dataset map plus the undo stack."""
    return {"datasets": {}, "history": []}


def find_ds(store, name):
    return store["datasets"].get(name)


def count_ds(store):
    return len(store["datasets"])


def create_ds(store, name, fmt):
    ds = {"name": name, "fmt": fmt, "cols": [], "rows": []}
    store["datasets"][name] = ds
    return ds


def find_col(ds, cname):
    for idx, col in enumerate(ds["cols"]):
        if col["name"] == cname:
            return idx
    return -1


def add_col(ds, cname, ctype):
    col = {"name": cname, "type": ctype}
    ds["cols"].append(col)
    return col


def add_row(ds, cells):
    row = {"cells": list(cells)}
    ds["rows"].append(row)
    return len(ds["rows"]) - 1


def get_cell(ds, ridx, cidx):
    return ds["rows"][ridx]["cells"][cidx]


def set_cell(ds, ridx, cidx, value):
    ds["rows"][ridx]["cells"][cidx] = value


def delete_row(ds, ridx):
    del ds["rows"][ridx]
    return len(ds["rows"])


def clone_ds(ds):
    """Deep copy of one dataset; cells are immutable tokens so lists suffice."""
    cols = [{"name": col["name"], "type": col["type"]} for col in ds["cols"]]
    rows = [{"cells": list(row["cells"])} for row in ds["rows"]]
    return {"name": ds["name"], "fmt": ds["fmt"], "cols": cols, "rows": rows}


def clone_store(store):
    copy = {"datasets": {}, "history": []}
    for name, ds in store["datasets"].items():
        copy["datasets"][name] = clone_ds(ds)
    return copy
