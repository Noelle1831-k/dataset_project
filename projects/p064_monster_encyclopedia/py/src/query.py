"""Record lookup and filtered search with deterministic ordering."""

import parser as P
import ranking as R
import store as S


def detail(state, args):
    """QUERY: render one full record line."""
    if len(args) != 1:
        return "ERR", "ARG"
    mid = P.parse_uint(args[0])
    if mid is None:
        return "ERR", "ARG"
    if mid < 1 or mid > 9999:
        return "ERR", "DOMAIN"
    mon = S.find(state, mid)
    if mon is None:
        return "ERR", "NOENT"
    flag = 1 if mon.defeated else 0
    text = "MONSTER %d %s %s %d %d %d %d %d %s %d %d" % (
        mon.mid, mon.name, mon.family, mon.tier, mon.hp, mon.atk, mon.def_,
        mon.reward, mon.weakness, flag, S.threat_score(mon))
    return "OK", text


def _match(mon, family, low, high):
    """Predicate shared by search and export style scans."""
    if family != "*" and mon.family != family:
        return False
    if mon.tier < low:
        return False
    if mon.tier > high:
        return False
    return True


def collect(state, family, low, high):
    """Filter the store in insertion order, before any sorting."""
    rows = []
    for mon in state["items"]:
        if _match(mon, family, low, high):
            rows.append(mon)
    return rows


def search(state, args):
    """SEARCH: filter, sort with tie-breaks, truncate and format rows."""
    if len(args) != 5:
        return "ERR", "ARG"
    family = args[0]
    if family != "*" and not P.is_word(family, P.FAMILY_MAX):
        return "ERR", "ARG"
    low = P.parse_uint(args[1])
    high = P.parse_uint(args[2])
    if low is None or high is None:
        return "ERR", "ARG"
    if low < 1 or low > 10 or high < 1 or high > 10:
        return "ERR", "DOMAIN"
    if low > high:
        return "ERR", "DOMAIN"
    mode = args[3]
    if not P.is_sort_mode(mode):
        return "ERR", "ARG"
    limit = P.parse_uint(args[4])
    if limit is None:
        return "ERR", "ARG"
    if limit < 0 or limit > S.CAPACITY:
        return "ERR", "DOMAIN"
    rows = collect(state, family, low, high)
    matched = len(rows)
    ordered = R.top(rows, mode, limit)
    lines = ["SEARCH %d %d" % (matched, len(ordered))]
    for mon in ordered:
        lines.append("ROW %d %s %s %d %d %d" % (mon.mid, mon.name, mon.family,
                                                mon.tier, mon.reward,
                                                S.threat_score(mon)))
    return "OK", "\n".join(lines)
