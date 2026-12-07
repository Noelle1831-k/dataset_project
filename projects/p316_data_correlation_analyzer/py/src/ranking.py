"""Deterministic multi-key ranking of variables by variance then name."""

from parser import parse_positive


def rank_key(var):
    return (-var.var_num(), var.name)


def command_rank(store, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    limit = parse_positive(args[0], 100)
    if limit is None:
        return ["ERR ARG"]
    ordered = sorted(store.variables, key=rank_key)
    rows = []
    for var in ordered:
        if len(rows) >= limit:
            break
        rows.append("R " + str(len(rows) + 1) + " " + var.name + " " +
                    str(var.mean_milli()) + " " + str(var.var_num()))
    lines = ["RANK " + str(limit) + " " + str(len(rows))]
    lines.extend(rows)
    return lines

