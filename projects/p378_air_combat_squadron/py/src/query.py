"""Predicate filtering and range scan queries over the roster."""

from parser import parse_int, valid_query_field, valid_op, compare


def matches(plane, field, op, value):
    """Evaluate one predicate against a plane attribute."""
    return compare(plane.field_value(field), op, value)


def filter_ids(sq, field, op, value):
    """Collect matching plane ids in ascending lexicographic order."""
    result = []
    for pid in sq.sorted_ids():
        plane = sq.find(pid)
        if plane is None:
            continue
        if matches(plane, field, op, value):
            result.append(pid)
    return result


def cmd_query(sq, args):
    """QUERY <field> <op> <value>."""
    if not sq.active:
        return "ERR NO_INIT"
    if len(args) != 4:
        return "ERR ARG"
    field = valid_query_field(args[1])
    op = valid_op(args[2])
    value = parse_int(args[3], -100000, 100000)
    if field is None or op is None or value is None:
        return "ERR ARG"
    matched = filter_ids(sq, field, op, value)
    lines = ["OK QUERY %d" % len(matched)]
    for pid in matched:
        lines.append(pid)
    return "\n".join(lines)
