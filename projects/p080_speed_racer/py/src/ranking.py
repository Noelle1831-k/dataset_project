"""Deterministic score ranking with lexicographic tie-breaking."""

import analytics


def ranked_cars(state):
    rows = []
    for cid in state.cars:
        car = state.cars[cid]
        best = analytics.best_race(state, cid)
        if best is None:
            continue
        score = analytics.race_score(best.total, car.mass)
        rows.append((score, best.total, cid))
    rows.sort(key=lambda row: (-row[0], row[2]))
    return rows


def cmd_rank(state, args):
    if args:
        return ["ERR ARGS"]
    rows = ranked_cars(state)
    lines = ["RANK %d" % len(rows)]
    pos = 1
    while pos <= len(rows):
        score, total, cid = rows[pos - 1]
        lines.append("RANK %d %s %d" % (pos, cid, score))
        pos += 1
    return lines
