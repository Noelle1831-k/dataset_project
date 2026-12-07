import query
import store


def rank_key(canvas):
    """Coverage first, then raw subject pixels, then ascending id."""
    return (-store.coverage_bp(canvas), -canvas["subject"], canvas["id"])


def order_by_rank(canvases):
    ordered = sorted(canvases, key=rank_key, reverse=False)
    return ordered


def rank(state, limit, floor):
    candidates = query.select_by_coverage(state, floor)
    ordered = order_by_rank(candidates)
    trimmed = ordered[:limit]
    return trimmed


def rank_lines(state, limit, floor):
    picked = rank(state, limit, floor)
    lines = ["OK " + str(len(picked))]
    pos = 0
    for canvas in picked:
        pos += 1
        score = store.coverage_bp(canvas)
        lines.append(" ".join([
            str(pos),
            canvas["id"],
            str(score),
            str(canvas["subject"]),
        ]))
    return lines
