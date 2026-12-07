"""Filtered listing queries over stored suites."""
from parser import parse_kind, parse_int
from ranking import sort_cases, format_case


def op_list(store, tok):
    if len(tok) < 2 or len(tok) > 3:
        return "ERR ARG"
    suite = store.find(tok[0])
    if suite is None:
        return "ERR SUITE"
    kind = -1
    if len(tok) == 3:
        kind = parse_kind(tok[2])
        if kind < 0:
            return "ERR KIND"
    rows = sort_cases(suite.cases, kind, 0)
    lines = []
    for c in rows:
        lines.append(format_case(c))
    lines.append("END LIST " + str(len(rows)))
    return "\n".join(lines)


def op_find(store, tok):
    if len(tok) != 4:
        return "ERR ARG"
    suite = store.find(tok[0])
    if suite is None:
        return "ERR SUITE"
    kind = parse_kind(tok[2])
    if kind < 0:
        return "ERR KIND"
    minwt = parse_int(tok[3])
    if minwt is None or minwt < 0 or minwt > 10000:
        return "ERR WEIGHT"
    rows = sort_cases(suite.cases, kind, minwt)
    lines = []
    for c in rows:
        lines.append(format_case(c))
    lines.append("END FIND " + str(len(rows)))
    return "\n".join(lines)
