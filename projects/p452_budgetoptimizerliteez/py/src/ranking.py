"""Deterministic top-K expense ranking with id tie-breaking."""

from parser import parse_int


def ranked_expenses(store):
    picks = []
    for entry in store.items:
        if entry.kind == "E":
            picks.append(entry)
    picks.sort(key=lambda e: (-e.cents, e.eid))
    return picks


def handle_rank(store, tokens):
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    count = parse_int(tokens[1])
    if count is None:
        return ["ERR SYNTAX"]
    if count < 1 or count > 100:
        return ["ERR BAD_N"]
    picks = ranked_expenses(store)
    limit = count if count < len(picks) else len(picks)
    lines = ["RANK " + str(limit)]
    pos = 0
    while pos < limit:
        entry = picks[pos]
        lines.append(str(pos + 1) + " " + str(entry.eid) + " " + entry.cat
                     + " " + str(entry.cents))
        pos += 1
    return lines
