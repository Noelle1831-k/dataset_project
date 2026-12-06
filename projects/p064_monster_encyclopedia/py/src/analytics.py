"""Aggregate statistics: integer mean/median, extremes and dominant family."""

import parser as P
import store as S


def _scope(state, args):
    """Resolve the optional family filter into a record list."""
    if len(args) > 1:
        return None, "ARG"
    if not args:
        return state["items"], None
    family = args[0]
    if not P.is_word(family, P.FAMILY_MAX):
        return None, "ARG"
    rows = []
    for mon in state["items"]:
        if mon.family == family:
            rows.append(mon)
    return rows, None


def _top_family(rows):
    """Most populous family, ties broken by lexicographically smaller name."""
    counts = {}
    for mon in rows:
        counts[mon.family] = counts.get(mon.family, 0) + 1
    best = "NONE"
    best_count = 0
    for family in sorted(counts.keys()):
        if counts[family] > best_count:
            best = family
            best_count = counts[family]
    return best


def _median(values):
    """Lower median of an already sorted list of non-negative integers."""
    size = len(values)
    if size == 0:
        return 0
    return values[(size - 1) // 2]


def stats(state, args):
    """STATS: single line report over all records or one family."""
    rows, code = _scope(state, args)
    if code is not None:
        return "ERR", code
    total = len(rows)
    defeated = 0
    reward_total = 0
    threats = []
    for mon in rows:
        if mon.defeated:
            defeated += 1
            reward_total += mon.reward
        threats.append(S.threat_score(mon))
    if total == 0:
        line = "STATS 0 0 0 0 0 0 0 NONE"
        return "OK", line
    threats.sort()
    mean = sum(threats) // total
    median = _median(threats)
    high = threats[total - 1]
    low = threats[0]
    line = "STATS %d %d %d %d %d %d %d %s" % (
        total, defeated, reward_total, mean, median, high, low,
        _top_family(rows))
    return "OK", line
