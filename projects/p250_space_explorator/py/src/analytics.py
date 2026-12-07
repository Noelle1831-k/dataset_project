"""Aggregate catalog statistics and deterministic report formatting."""

import ranking


def type_histogram(state):
    counts = {}
    for body_id in state.sorted_ids():
        body_type = state.bodies[body_id]["type"]
        if body_type in counts:
            counts[body_type] += 1
        else:
            counts[body_type] = 1
    return counts


def stats_rows(state):
    count = state.count()
    if count == 0:
        return [
            "COUNT 0",
            "DIST_TOTAL 0",
            "DIST_MEAN 0",
            "RADIUS_MEDIAN 0",
            "MOONS_TOTAL 0",
            "TOP_TYPE none",
            "END 0",
        ]
    total_dist = 0
    total_moons = 0
    radii = []
    for body_id in state.sorted_ids():
        body = state.bodies[body_id]
        total_dist += body["dist"]
        total_moons += body["moons"]
        radii.append(body["radius"])
    radii.sort()
    median = radii[(count - 1) // 2]
    counts = type_histogram(state)
    candidates = sorted(counts.keys(), key=lambda name: (-counts[name], name))
    top_type = candidates[0]
    return [
        "COUNT {}".format(count),
        "DIST_TOTAL {}".format(total_dist),
        "DIST_MEAN {}".format(total_dist // count),
        "RADIUS_MEDIAN {}".format(median),
        "MOONS_TOTAL {}".format(total_moons),
        "TOP_TYPE {}".format(top_type),
        "END {}".format(count),
    ]
