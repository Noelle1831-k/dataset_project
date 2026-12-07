"""Deterministic multi-key ranking with stable id tie-breaking."""
import analytics
from parser import format_err, join_fields, parse_int, parse_type
from query import select_by_type
from store import building_distance, road_distances

MAX_RANK = 1024


def score_pair(city, dist, item):
    """Build (record, value) so sorting never recomputes the BFS."""
    distance = building_distance(city, dist, item)
    served = 1 if (distance >= 0 and distance <= analytics.SERVED_RANGE) else 0
    return (item, analytics.contribution(item, served))


def order_pairs(pairs):
    """Value descending, then ascending entity id - never locale dependent."""
    return sorted(pairs, key=lambda pair: (-pair[1], pair[0]["id"]))


def do_rank(city, tokens):
    """Top-K listing, optionally restricted to a single building type."""
    if len(tokens) < 1 or len(tokens) > 2:
        return format_err("ARGS")
    limit = parse_int(tokens[0])
    if limit is None:
        return format_err("ARGS")
    if limit <= 0:
        return format_err("RANGE")
    btype = -1
    if len(tokens) == 2:
        btype = parse_type(tokens[1])
        if btype < 0:
            return format_err("TYPE")
    picked = select_by_type(city, btype)
    dist = road_distances(city)
    pairs = []
    for item in picked:
        pairs.append(score_pair(city, dist, item))
    pairs = order_pairs(pairs)
    if limit > len(pairs):
        limit = len(pairs)
    lines = ["RANK " + str(limit)]
    position = 1
    for item, value in pairs[:limit]:
        text = "#" + str(position) + " " + str(item["id"]) + " "
        text = text + analytics.type_label(item["type"]) + " VAL " + str(value)
        lines.append(text)
        position = position + 1
    return "\n".join(lines)

