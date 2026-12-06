"""Filtering and range scans over the exercise library."""

from parser import parse_equip, parse_int, parse_muscle


def _row(ex):
    """Canonical single-line rendering for listing queries."""
    return ex.exid + " " + ex.name + " " + ex.muscle + " " + str(ex.intensity)


def filter_exercises(store, field, value):
    """Return the exercises matching one predicate in ascending id order."""
    if field == "all":
        return [store.exercises[i] for i in store.sorted_ids()]
    if field == "muscle":
        muscle = parse_muscle(value)
        if muscle is None:
            return None
        return [store.exercises[i] for i in store.sorted_ids()
                if store.exercises[i].muscle == muscle]
    if field == "equip":
        equip = parse_equip(value)
        if equip is None:
            return None
        return [store.exercises[i] for i in store.sorted_ids()
                if store.exercises[i].equip == equip]
    if field == "intensity":
        level = parse_int(value)
        if level is None or level < 1 or level > 5:
            return None
        return [store.exercises[i] for i in store.sorted_ids()
                if store.exercises[i].intensity == level]
    return None


def list_command(store, tokens):
    """LIST all | LIST muscle|equip|intensity <value>"""
    if len(tokens) == 2:
        if tokens[1] != "all":
            return ["ERR ARG"]
        rows = filter_exercises(store, "all", None)
    elif len(tokens) == 3:
        field = tokens[1]
        if field not in ("muscle", "equip", "intensity"):
            return ["ERR ARG"]
        rows = filter_exercises(store, field, tokens[2])
        if rows is None:
            if field == "muscle":
                return ["ERR MUSCLE"]
            if field == "equip":
                return ["ERR EQUIP"]
            return ["ERR ARG"]
    else:
        return ["ERR ARG"]
    lines = ["LIST " + str(len(rows))]
    for ex in rows:
        lines.append(_row(ex))
    return lines

