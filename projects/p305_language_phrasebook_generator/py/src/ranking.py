"""Goal-weighted priority scoring, top-K ranking and greedy study planning."""

from parser import CATEGORIES, parse_goal, parse_int

WEIGHTS = {
    "travel": [30, 25, 25, 15, 20, 5],
    "fluency": [12, 14, 10, 11, 9, 20],
    "business": [20, 15, 5, 10, 5, 30],
    "exam": [15, 18, 12, 10, 8, 25],
}


def score_of(rec, goal):
    slot = CATEGORIES.index(rec.cat)
    weight = WEIGHTS[goal][slot]
    return weight * 10 + rec.mastery * 3 + rec.level * 7


def ordered(store, goal):
    scored = []
    for pid in store.ids_sorted():
        rec = store.get(pid)
        scored.append((score_of(rec, goal), rec))
    scored.sort(key=lambda pair: (-pair[0], pair[1].id))
    return scored


def do_rank(store, args):
    if len(args) != 2:
        return ["ERR SYNTAX"]
    k = parse_int(args[0])
    if k is None or k < 0:
        return ["ERR ARG"]
    goal = parse_goal(args[1])
    if goal is None:
        return ["ERR GOAL"]
    cands = ordered(store, goal)
    limit = k if k < len(cands) else len(cands)
    out = ["CNT %d" % limit]
    pos = 0
    while pos < limit:
        rec = cands[pos][1]
        out.append("%d %s %d" % (pos + 1, rec.id, cands[pos][0]))
        pos += 1
    return out


def do_plan(store, args):
    if len(args) != 2:
        return ["ERR SYNTAX"]
    goal = parse_goal(args[0])
    if goal is None:
        return ["ERR GOAL"]
    budget = parse_int(args[1])
    if budget is None or budget < 0:
        return ["ERR ARG"]
    cands = ordered(store, goal)
    picked = []
    cost = 0
    score = 0
    index = 0
    while index < len(cands):
        if cost >= budget:
            break
        current = cands[index][0]
        rec = cands[index][1]
        index += 1
        step = rec.cost()
        if cost + step > budget:
            continue
        cost += step
        score += current
        picked.append(rec.id)
    out = ["PLAN %d %d %d" % (len(picked), cost, score)]
    for pid in picked:
        out.append(pid)
    return out
