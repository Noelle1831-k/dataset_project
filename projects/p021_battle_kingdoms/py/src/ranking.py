"""Deterministic multi-key ranking with total tie-break ordering."""


def compare(left, right):
    score_left = left.score()
    score_right = right.score()
    if score_left != score_right:
        return -1 if score_left > score_right else 1
    if left.army != right.army:
        return -1 if left.army > right.army else 1
    if left.id < right.id:
        return -1
    if left.id > right.id:
        return 1
    return 0


class _Key:
    def __init__(self, kingdom):
        self.kingdom = kingdom

    def __lt__(self, other):
        return compare(self.kingdom, other.kingdom) < 0


def rank(store, limit):
    if limit < 1:
        return "ERR ARG"
    pool = [store.get(kid) for kid in store.alive_ids()]
    pool.sort(key=_Key)
    rows = pool[:limit]
    if not rows:
        return "RANK 0"
    lines = []
    position = 1
    for kingdom in rows:
        lines.append("RANK %d %s %d %d" % (position, kingdom.id, kingdom.score(), kingdom.army))
        position += 1
    return "\n".join(lines)


def leader(store):
    pool = [store.get(kid) for kid in store.alive_ids()]
    if not pool:
        return None
    best = pool[0]
    for kingdom in pool[1:]:
        if compare(kingdom, best) < 0:
            best = kingdom
    return best
