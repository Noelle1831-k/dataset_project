"""Deterministic top-K ranking with explicit multi-key tie-breaking."""

from parser import parse_uint, valid_form


def parse_rank(args):
    if len(args) != 2:
        return None, None, "SYNTAX"
    form, count_raw = args
    if form != "*" and not valid_form(form):
        return None, None, "FORM"
    count = parse_uint(count_raw)
    if count is None or count < 1 or count > 200:
        return None, None, "RANGE"
    return form, count, ""


def rank_records(store, form, count):
    selected = []
    for record in store.records:
        if form == "*" or record.form == form:
            selected.append(record)
    selected.sort(key=lambda record: (-record.rating, record.duration, record.id))
    return selected[:count]


def format_rank(records):
    lines = ["TOP " + str(len(records))]
    position = 1
    for record in records:
        lines.append(f"RANK {position} {record.id} {record.rating} {record.duration}")
        position += 1
    return lines
