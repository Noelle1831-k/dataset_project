"""Deterministic top-K ranking with value/ID tie-breaking."""

from parser import is_ident, parse_uint
from query import matching


def sort_key(record):
    """Primary key: descending value; secondary: ascending record id."""
    return (-record.value, record.rid)


def ranked(dataset, group, limit):
    """Filtered records ordered by the deterministic sort key."""
    rows = matching(dataset, group)
    rows.sort(key=sort_key)
    if limit < len(rows):
        return rows[:limit]
    return rows


def format_rank(position, record):
    return "RANK %d %d %s %d" % (
        position, record.rid, record.name, record.value)


def do_rank(store, tokens):
    if len(tokens) != 3 and len(tokens) != 4:
        return "ERR SYNTAX"
    name = tokens[1]
    if not is_ident(name):
        return "ERR BAD_ARG"
    dataset = store.find(name)
    if dataset is None:
        return "ERR NO_DS"
    limit = parse_uint(tokens[2])
    if limit is None or limit == 0:
        return "ERR BAD_ARG"
    group = None
    if len(tokens) == 4:
        group = tokens[3]
        if not is_ident(group):
            return "ERR BAD_ARG"
    rows = ranked(dataset, group, limit)
    lines = ["OK RANK %d" % len(rows)]
    position = 1
    for record in rows:
        lines.append(format_rank(position, record))
        position += 1
    lines.append("END")
    return "\n".join(lines)
