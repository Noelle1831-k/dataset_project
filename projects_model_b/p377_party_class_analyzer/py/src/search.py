"""Predicate filtering, bounded range scans and best-party enumeration."""

from domain import STAT_MAX, STAT_MIN

PARTY_MIN_SIZE = 1
PARTY_MAX_SIZE = 4


def in_range(value, low, high):
    """Inclusive range predicate that tolerates open bounds."""
    if low is not None and value < low:
        return False
    if high is not None and value > high:
        return False
    return True


def filter_members(members, klass=None, role=None, min_atk=None, max_atk=None):
    """Apply all supplied predicates to an id-sorted member list."""
    selected = []
    for member in members:
        if klass is not None and member.klass != klass:
            continue
        if role is not None and member.role != role:
            continue
        if not in_range(member.atk, min_atk, max_atk):
            continue
        selected.append(member)
    return selected


def party_score(members):
    """Exact integer balance score for one candidate subset."""
    count = len(members)
    if count == 0:
        return 0
    off = 0
    guard = 0
    sup = 0
    classes = set()
    roles = set()
    for member in members:
        off += member.atk
        guard += member.guard
        sup += member.sup
        classes.add(member.klass)
        roles.add(member.role)
    total = off + guard + sup
    highest = max(off, guard, sup)
    lowest = min(off, guard, sup)
    balance = (lowest * 1000) // highest if highest > 0 else 0
    synergy = len(classes) * 12
    coverage = 40 if len(roles) == 3 else 0
    return (total // count) + (balance // 10) + synergy + coverage


def best_party(members, size):
    """Enumerate ascending id combinations; keep the first maximal score.

    Returns (ids, score, error). Ties therefore resolve to the
    lexicographically smallest id tuple because enumeration is ordered.
    """
    if size < PARTY_MIN_SIZE or size > PARTY_MAX_SIZE:
        return None, 0, "PARTY_SIZE"
    if len(members) < size:
        return None, 0, "PARTY_SIZE"
    best = {"ids": None, "score": -1}
    chosen = []

    def visit(start):
        if len(chosen) == size:
            score = party_score(chosen)
            if score > best["score"]:
                best["score"] = score
                best["ids"] = [member.ident for member in chosen]
            return
        need = size - len(chosen)
        limit = len(members) - need + 1
        for index in range(start, limit):
            chosen.append(members[index])
            visit(index + 1)
            chosen.pop()

    visit(0)
    return best["ids"], best["score"], None


def clamp_stat(text_value):
    """Guard helper for optional bounds already decoded by the lexer."""
    if text_value is None:
        return None
    if text_value < STAT_MIN or text_value > STAT_MAX:
        return None
    return text_value
