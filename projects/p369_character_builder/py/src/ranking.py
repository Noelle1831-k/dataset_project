"""Deterministic multi-key ranking with explicit tie-breaking."""

from parser import is_int, to_int, in_range
from analytics import char_score


def rank_key(ch):
    """Primary descending score, then descending level, then id ascending."""
    return (-char_score(ch), -ch.level, ch.cid)


def order(store):
    """Sort a copy of the population without mutating the store."""
    pool = [ch for ch in store.scan()]
    pool.sort(key=rank_key)
    return pool


def cmp_chars(a, b):
    """Comparator form mirroring rank_key, used by non-key sort fallbacks."""
    sa = char_score(a)
    sb = char_score(b)
    if sa != sb:
        if sa > sb:
            return -1
        return 1
    if a.level != b.level:
        if a.level > b.level:
            return -1
        return 1
    if a.cid < b.cid:
        return -1
    if a.cid > b.cid:
        return 1
    return 0


def top_k(store, k):
    """Return at most k leading characters under the deterministic order."""
    ordered = order(store)
    limit = k
    if limit > len(ordered):
        limit = len(ordered)
    picked = []
    i = 0
    while i < limit:
        picked.append(ordered[i])
        i += 1
    return picked


def cmd_top(store, args, out):
    """Emit the TOP header plus TRANK rows for a validated k."""
    if len(args) != 1 or not is_int(args[0]):
        out.append("ERR ARGS")
        return False
    k = to_int(args[0])
    if not in_range(k, 1, 100):
        out.append("ERR RANGE")
        return False
    picked = top_k(store, k)
    out.append("TOP " + str(len(picked)))
    for i in range(len(picked)):
        ch = picked[i]
        out.append("TRANK " + str(i + 1) + " " + ch.cid + " "
                   + str(char_score(ch)))
    return True
