"""Filtering and range-scan queries over stored variables and samples."""

from parser import is_name, parse_index


def query_list(store, args):
    if len(args) > 1:
        return ["ERR SYNTAX"]
    group = None
    if len(args) == 1:
        if not is_name(args[0]):
            return ["ERR NAME"]
        group = args[0]
    rows = []
    for var in store.ordered():
        if group is not None and var.group != group:
            continue
        rows.append("VAR " + var.name + " " + var.group + " " + str(var.count()))
    lines = ["LIST " + str(len(rows))]
    lines.extend(rows)
    return lines


def query_range(store, args):
    if len(args) != 3:
        return ["ERR SYNTAX"]
    name = args[0]
    low = parse_index(args[1])
    high = parse_index(args[2])
    if low is None or high is None or low > high:
        return ["ERR RANGE"]
    var = store.lookup(name)
    if var is None:
        return ["ERR NOENT"]
    rows = []
    for pair in var.samples:
        if pair[0] < low or pair[0] > high:
            continue
        rows.append("PT " + str(pair[0]) + " " + str(pair[1]))
    lines = ["RANGE " + name + " " + str(len(rows))]
    lines.extend(rows)
    return lines


def matching_pairs(var, group):
    if group is None or var.group == group:
        return var.samples
    return []
