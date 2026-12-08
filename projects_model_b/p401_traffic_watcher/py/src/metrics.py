"""Integer statistical rollups and canonical output formatting."""
from domain import STATUSES

STATUS_KEYS = {status: status.lower() for status in STATUSES}


def floor_mean(values):
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def lower_median(values):
    if not values:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def nearest_rank(values, percent):
    if not values:
        return 0
    ordered = sorted(values)
    rank = (percent * len(ordered) + 99) // 100
    index = rank - 1
    if index < 0:
        index = 0
    if index >= len(ordered):
        index = len(ordered) - 1
    return ordered[index]


def action_line(verb, segment):
    return ("OK " + verb + " id=" + segment.id + " status=" + segment.status +
            " score=" + str(segment.score))


def report_entity_line(segment):
    return ("OK REPORT id=" + segment.id + " name=" + segment.name +
            " speed=" + str(segment.speed) + " flow=" + str(segment.flow) +
            " occ=" + str(segment.occ) + " score=" + str(segment.score) +
            " status=" + segment.status)


def aggregate_line(segments, counts, top_id):
    speeds = [segment.speed for segment in segments]
    occupations = [segment.occ for segment in segments]
    scores = [segment.score for segment in segments]
    parts = ["OK REPORT",
             "count=" + str(len(segments))]
    for status in STATUSES:
        parts.append(STATUS_KEYS[status] + "=" + str(counts.get(status, 0)))
    parts.extend([
        "avg_speed=" + str(floor_mean(speeds)),
        "avg_occ=" + str(floor_mean(occupations)),
        "avg_score=" + str(floor_mean(scores)),
        "median_speed=" + str(lower_median(speeds)),
        "p90_score=" + str(nearest_rank(scores, 90)),
        "top_id=" + top_id,
    ])
    return " ".join(parts)


def filter_header(total):
    return "OK FILTER count=" + str(total)


def filter_row(segment):
    return ("ROW id=" + segment.id + " score=" + str(segment.score) +
            " status=" + segment.status + " speed=" + str(segment.speed) +
            " occ=" + str(segment.occ))


def leaderboard_header(total):
    return "OK LEADERBOARD count=" + str(total)


def leaderboard_row(rank, segment):
    return ("RANK rank=" + str(rank) + " id=" + segment.id +
            " score=" + str(segment.score) + " status=" + segment.status)
