"""Inclusive range scans, category filtering and listing output."""

from parser import parse_int, valid_cat


def matches(entry, cat, low, high):
    if cat != "ALL" and entry.cat != cat:
        return False
    if entry.cents < low or entry.cents > high:
        return False
    return True


def handle_list(store, tokens):
    if len(tokens) != 4:
        return ["ERR SYNTAX"]
    cat = tokens[1]
    if cat != "ALL" and not valid_cat(cat):
        return ["ERR BAD_CAT"]
    low = parse_int(tokens[2])
    high = parse_int(tokens[3])
    if low is None or high is None:
        return ["ERR BAD_RANGE"]
    if low > high or high > 1000000000:
        return ["ERR BAD_RANGE"]
    rows = []
    for entry in store.items:
        if matches(entry, cat, low, high):
            rows.append(entry)
    rows.sort(key=lambda e: (e.day, e.eid))
    lines = ["LIST " + str(len(rows))]
    for entry in rows:
        lines.append(str(entry.eid) + " " + entry.kind + " " + entry.cat + " "
                     + str(entry.cents) + " " + str(entry.day))
    return lines
