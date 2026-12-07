"""Deterministic multi-key ranking with stable tie breaking."""

from parser import ParseError, parse_int, require
def rank_key(s):
    """Score desc, surviving hp desc, identifier asc."""
    return (-s.score, -s.hp, s.sid)


def select_top(world, k):
    """Return at most k survivors in ranked order."""
    ordered = sorted(world.survivors, key=rank_key)
    if k > len(ordered):
        k = len(ordered)
    return ordered[:k]


def cmd_rank(world, tokens):
    """Print the leaderboard prefix of the requested size."""
    require(tokens, 2)
    k = parse_int(tokens[1])
    if k <= 0:
        raise ParseError("ARG")
    rows = select_top(world, k)
    lines = ["RANK %d" % len(rows)]
    for pos in range(len(rows)):
        s = rows[pos]
        lines.append("R %d %s %d %d %d" % (pos + 1, s.sid, s.score, s.hp, s.zone))
    return "\n".join(lines)
