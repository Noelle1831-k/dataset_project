"""Filtering, group scans and row-oriented listing commands."""

from parser import is_ident, parse_uint
from store import MAX_DATASETS, MAX_ROWS, Record


def matching(dataset, group):
    """All records of a dataset, optionally restricted to one group."""
    if group is None:
        return list(dataset.records)
    selected = []
    for record in dataset.records:
        if record.group == group:
            selected.append(record)
    return selected


def format_row(record):
    return "ROW %d %s %s %d" % (
        record.rid, record.name, record.group, record.value)


def do_list(store, tokens):
    if len(tokens) != 2 and len(tokens) != 3:
        return "ERR SYNTAX"
    name = tokens[1]
    if not is_ident(name):
        return "ERR BAD_ARG"
    dataset = store.find(name)
    if dataset is None:
        return "ERR NO_DS"
    group = None
    if len(tokens) == 3:
        group = tokens[2]
        if not is_ident(group):
            return "ERR BAD_ARG"
    rows = matching(dataset, group)
    lines = ["OK LIST %d" % len(rows)]
    for record in rows:
        lines.append(format_row(record))
    lines.append("END")
    return "\n".join(lines)
