"""Deterministic multi-key ranking of solved levels."""

from parser import parse_int

MAX_TOP = 50


def _rank_key(level):
    """Higher scores first, then ascending identifier as the tie-breaker."""
    return (-level.score, level.id)


def top_levels(store, toks):
    """Emit the top-k solved levels ordered by the ranking key."""
    if len(toks) != 2:
        return ["ERR SYNTAX"]
    k = parse_int(toks[1])
    if k is None:
        return ["ERR SYNTAX"]
    if k < 1 or k > MAX_TOP:
        return ["ERR BAD_K"]
    solved = store.solved()
    if len(solved) == 0:
        return ["TOP 0"]
    ordered = sorted(solved, key=_rank_key)
    picked = ordered[:k]
    lines = ["TOP %d" % len(picked)]
    position = 1
    for level in picked:
        lines.append("RANK %d %s %d %d" % (
            position, level.id, level.score, level.attempts))
        position += 1
    return lines


def best_score(store):
    """Return the maximum solved score, or zero when nothing is solved."""
    best = 0
    for level in store.solved():
        if level.score > best:
            best = level.score
    return best
