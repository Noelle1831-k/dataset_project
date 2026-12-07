"""Filtering, range scans and listing of catalog records."""

import ranking


def list_rows(state, body_type, max_dist):
    rows = []
    for body_id in state.sorted_ids():
        body = state.bodies[body_id]
        if body_type != "ALL" and body["type"] != body_type:
            continue
        if max_dist is not None and body["dist"] > max_dist:
            continue
        score = ranking.score_of(body)
        rows.append(
            "{} {} {} {} {} {} {}".format(
                body["id"],
                body["name"],
                body["type"],
                body["dist"],
                body["radius"],
                body["moons"],
                score,
            )
        )
    rows.append("END {}".format(len(rows)))
    return rows
