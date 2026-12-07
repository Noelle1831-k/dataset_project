"""Deterministic class ranking and budgeted party optimization."""

from parser import expect_args, parse_int


def rating(rec):
    return rec.power * 100 + rec.synergy * 10 - rec.cost


def role_bonus(distinct):
    if distinct >= 4:
        return 150
    if distinct == 3:
        return 80
    if distinct == 2:
        return 30
    return 0


def top_records(store, tokens):
    args = expect_args(tokens, 2)
    if args is None:
        return "ERR SYNTAX"
    limit = parse_int(args[0], 1, 15)
    if limit is None:
        return "ERR RANGE"
    ranked = sorted(store.ordered(), key=lambda rec: (-rating(rec), rec.id))[:limit]
    if not ranked:
        return "TOP NONE"
    parts = ["{}:{}".format(rec.id, rating(rec)) for rec in ranked]
    return "TOP {} {}".format(len(ranked), " ".join(parts))


def best_party(store, tokens):
    args = expect_args(tokens, 3)
    if args is None:
        return "ERR SYNTAX"
    budget = parse_int(args[0], 0, 1000000000)
    size = parse_int(args[1], 1, 15)
    if budget is None or size is None:
        return "ERR RANGE"
    items = store.ordered()
    n = len(items)
    if size > n:
        return "PARTY NONE"
    best = None
    for mask in range(1 << n):
        if mask.bit_count() != size:
            continue
        power = cost = synergy = 0
        roles = set()
        chosen = []
        for index, rec in enumerate(items):
            if mask & (1 << index):
                power += rec.power
                cost += rec.cost
                synergy += rec.synergy
                roles.add(rec.role)
                chosen.append(rec.id)
        if cost > budget:
            continue
        score = power + synergy + role_bonus(len(roles))
        ids = ",".join(chosen)
        if best is None or score > best[0] or (score == best[0] and cost < best[1]) or (score == best[0] and cost == best[1] and ids < best[2]):
            best = (score, cost, ids)
    if best is None:
        return "PARTY NONE"
    return "PARTY {} {} {}".format(best[0], best[1], best[2])
