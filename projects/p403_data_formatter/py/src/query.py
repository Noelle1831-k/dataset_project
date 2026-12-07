"""Filtering and row formatting."""

try:
    from . import parser
except ImportError:
    import parser


def format_row(record):
    return "ROW %d %s %d %s %d" % (
        record["id"], record["name"], record["score"], record["city"], record["active"]
    )


def compare(left, right, op):
    if op == "EQ":
        return left == right
    if op == "NE":
        return left != right
    if op == "LT":
        return left < right
    if op == "LE":
        return left <= right
    if op == "GT":
        return left > right
    if op == "GE":
        return left >= right
    return False


def query_records(store, args):
    if len(args) == 1 and args[0] == "ALL":
        rows = store.all_records()
        return [format_row(record) for record in rows] + ["COUNT %d" % len(rows)]
    if len(args) != 3:
        return ["ERR ARGS"]
    field, op, text = args[0], args[1].upper(), args[2]
    if op not in parser.OPS:
        return ["ERR ARGS"]
    if field in parser.NUM_FIELDS:
        value = parser.parse_int(text)
        if value is None:
            return ["ERR VALUE"]
    elif field in parser.STR_FIELDS:
        if op not in ("EQ", "NE") or not parser.is_word(text):
            return ["ERR ARGS"] if op not in ("EQ", "NE") else ["ERR VALUE"]
        value = text
    else:
        return ["ERR ARGS"]
    matches = []
    for record in store.all_records():
        if compare(record[field], value, op):
            matches.append(format_row(record))
    matches.append("COUNT %d" % len(matches))
    return matches
