"""Deterministic multi-key ranking with explicit tie-breaking."""

from parser import parse_int

DEFAULT_K = 3
MAX_K = 50


def rank_key(plane):
    """Power descending, then speed descending, then id ascending."""
    return (-plane.power(), -plane.speed, plane.pid)


def ordered_planes(sq):
    arr = []
    for plane in sq.planes:
        arr.append(plane)
    arr.sort(key=rank_key)
    return arr


def top_k(sq, k):
    arr = ordered_planes(sq)
    if k >= len(arr):
        return arr
    return arr[:k]


def cmd_rank(sq, args):
    """RANK [k] — list the strongest aircraft."""
    if not sq.active:
        return "ERR NO_INIT"
    if len(args) == 1:
        k = DEFAULT_K
    elif len(args) == 2:
        k = parse_int(args[1], 1, MAX_K)
    else:
        return "ERR ARG"
    if k is None:
        return "ERR ARG"
    chosen = top_k(sq, k)
    lines = ["OK RANK %d" % len(chosen)]
    for plane in chosen:
        lines.append("%s %d" % (plane.pid, plane.power()))
    return "\n".join(lines)
