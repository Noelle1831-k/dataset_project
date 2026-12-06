"""Deterministic scoring and top-K ranking with explicit tie-breaking."""

from parser import parse_int

RANK_LIMIT = 1000


def score(trip):
    """Integer score: rating weight, duration weight and cost in dollars."""
    return trip["rating"] * 10 + trip["days"] * 2 + trip["cost"] // 1000


def outranks(left, right):
    """Higher score first; equal scores fall back to the smaller identifier."""
    left_score = score(left)
    right_score = score(right)
    if left_score != right_score:
        return left_score > right_score
    return left["id"] < right["id"]


def ranked(store):
    result = list(store.trips.values())
    for i in range(1, len(result)):
        probe = result[i]
        j = i - 1
        while j >= 0 and outranks(probe, result[j]):
            result[j + 1] = result[j]
            j -= 1
        result[j + 1] = probe
    return result


def render_rank(store, argv):
    if len(argv) != 1:
        return ["ERR SYNTAX"]
    limit = parse_int(argv[0])
    if limit is None:
        return ["ERR SYNTAX"]
    if limit < 1 or limit > RANK_LIMIT:
        return ["ERR RANGE"]
    ordered = ranked(store)
    take = limit
    if take > len(ordered):
        take = len(ordered)
    lines = ["RANK {0}".format(take)]
    index = 1
    while index <= take:
        trip = ordered[index - 1]
        lines.append("R {0} {1} {2}".format(index, trip["id"], score(trip)))
        index += 1
    return lines
