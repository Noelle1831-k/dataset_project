from query import structure_score


def rank_key(item):
    return (-structure_score(item), item["id"])


def top_k(state, k):
    candidates = []
    for it in state["items"]:
        if it["active"]:
            candidates.append(it)
    candidates.sort(key=rank_key)
    picked = candidates[:k]
    lines = []
    for it in picked:
        lines.append("%d %d" % (it["id"], structure_score(it)))
    lines.append("END %d" % len(picked))
    return lines


def best_structure(state):
    best = None
    best_score = 0
    for it in state["items"]:
        if not it["active"]:
            continue
        score = structure_score(it)
        if best is None or score > best_score:
            best = it
            best_score = score
        elif score == best_score and it["id"] < best["id"]:
            best = it
    return (best, best_score)


def top_line(state):
    best, score = best_structure(state)
    if best is None:
        return "TOP -1 0"
    return "TOP %d %d" % (best["id"], score)
