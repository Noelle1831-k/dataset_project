"""Date-range filtering and stable record rendering."""

from parser import parse_date


def format_record(record):
    return "REC %d %d %d %d %d %d %d" % (
        record.id, record.date, record.steps, record.sleep,
        record.calories, record.stress, record.score())


def select_range(state, start, end):
    chosen = []
    for record in state.all_records():
        if record.date < start:
            continue
        if record.date > end:
            continue
        chosen.append(record)
    chosen.sort(key=lambda item: (item.date, item.id))
    return chosen


def cmd_list(state, args):
    if len(args) != 2:
        return ["ERR ARG"]
    start = parse_date(args[0])
    end = parse_date(args[1])
    if start is None or end is None:
        return ["ERR DATE"]
    if start > end:
        return ["ERR RANGE"]
    rows = select_range(state, start, end)
    lines = ["LIST %d" % len(rows)]
    for record in rows:
        lines.append(format_record(record))
    return lines
