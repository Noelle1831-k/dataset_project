"""Filtered listings over the leg table, always ordered by id."""

from parser import parse_mode, valid_name


def cmd_list(store, args):
    """LIST with an optional MODE / FROM / TO predicate."""
    field = None
    value = None
    if len(args) == 2:
        field = args[0]
        value = args[1]
        if field not in ("MODE", "FROM", "TO"):
            return ["ERR ARGS"]
        if field == "MODE":
            mode = parse_mode(value)
            if mode is None:
                return ["ERR SYNTAX"]
            value = mode
        elif not valid_name(value):
            return ["ERR SYNTAX"]
    elif len(args) != 0:
        return ["ERR ARGS"]

    selected = []
    for leg in store.all_sorted():
        if field == "MODE" and leg["mode"] != value:
            continue
        if field == "FROM" and leg["src"] != value:
            continue
        if field == "TO" and leg["dst"] != value:
            continue
        selected.append(leg)

    lines = ["OK " + str(len(selected))]
    for leg in selected:
        lines.append(
            " ".join(
                [
                    leg["id"],
                    leg["src"],
                    leg["dst"],
                    leg["mode"],
                    str(leg["dist"]),
                    str(leg["cost"]),
                    str(leg["mins"]),
                    str(leg["traffic"]),
                ]
            )
        )
    return lines
