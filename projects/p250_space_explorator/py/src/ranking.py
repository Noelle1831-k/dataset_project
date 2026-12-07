"""Deterministic multi-key ranking, score computation and greedy routing."""

METRIC_FIELDS = ("score", "dist", "radius", "moons")


def score_of(body):
    return body["radius"] * 3 + body["moons"] * 50 - body["dist"]


def metric_value(body, field):
    if field == "score":
        return score_of(body)
    if field == "dist":
        return body["dist"]
    if field == "radius":
        return body["radius"]
    return body["moons"]


def top_rows(state, field, limit):
    ordered = sorted(
        state.bodies.values(),
        key=lambda body: (-metric_value(body, field), body["id"]),
    )
    shown = min(limit, len(ordered))
    rows = []
    rank = 0
    for body in ordered[:shown]:
        rank += 1
        rows.append("{} {} {}".format(rank, body["id"], metric_value(body, field)))
    rows.append("END {}".format(shown))
    return rows


def route_rows(state, start, budget):
    current = state.find(start)
    visited = [start]
    total = 0
    while True:
        best_id = None
        best_hop = None
        for body_id in state.sorted_ids():
            if body_id in visited:
                continue
            candidate = state.bodies[body_id]
            hop = abs(candidate["dist"] - current["dist"])
            if best_hop is None or hop < best_hop:
                best_id = body_id
                best_hop = hop
            elif hop == best_hop and body_id < best_id:
                best_id = body_id
        if best_id is None:
            break
        if total + best_hop > budget:
            break
        total += best_hop
        visited.append(best_id)
        current = state.bodies[best_id]
    return [
        "ROUTE " + " ".join(visited),
        "COST {}".format(total),
        "END {}".format(len(visited)),
    ]
