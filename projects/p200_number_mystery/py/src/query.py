"""Read-only queries: level rendering and filtered listings."""

from parser import FILTERS, parse_id, parse_rule


def _matches(level, filt):
    if filt == "ALL":
        return True
    if filt == "SOLVED":
        return level.solved
    if filt == "UNSOLVED":
        return not level.solved
    return level.gen == filt


def show_level(store, toks):
    """Render a level header plus its generated sequence."""
    if len(toks) != 2:
        return ["ERR SYNTAX"]
    lid = parse_id(toks[1])
    if lid is None:
        return ["ERR SYNTAX"]
    level = store.get(lid)
    if level is None:
        return ["ERR NO_LEVEL"]
    status = "SOLVED" if level.solved else "OPEN"
    head = "LEVEL %s %s %s %d %s %d %d %d" % (
        lid, level.gen, level.op, level.n, status,
        level.attempts, level.hints, level.score)
    body = "SEQ " + " ".join([str(value) for value in level.seq])
    return [head, body]


def list_levels(store, toks):
    """List levels selected by status or generator rule, ascending by id."""
    if len(toks) != 2:
        return ["ERR SYNTAX"]
    filt = parse_rule(toks[1], FILTERS)
    if filt is None:
        return ["ERR BAD_FILTER"]
    picked = []
    for level in store.ordered():
        if _matches(level, filt):
            picked.append(level)
    lines = ["LIST %s %d" % (filt, len(picked))]
    for level in picked:
        status = "SOLVED" if level.solved else "OPEN"
        lines.append("LEVEL %s %s %s %s %d" % (
            level.id, level.gen, level.op, status, level.score))
    return lines
