"""Road lookup, predicate filtering and view formatting."""

import parser


def road_view(road):
    """One QUERY response line."""
    return "ROAD %s %s %s %d %d %d %d %d %d" % (
        road["id"], road["src"], road["dst"], road["cap"], road["demand"],
        road["cost"], road["queue"], road["flow"], road["moved"])


def matching(city, node, min_queue):
    """Filter roads by source node (None = any) and queue floor."""
    picked = []
    for road in city.roads:
        keep = True
        if node is not None and road["src"] != node:
            keep = False
        if road["queue"] < min_queue:
            keep = False
        if keep:
            picked.append(road)
    return picked


def congestion_bp(road):
    """Queue pressure in basis points, floored over a positive capacity."""
    value = road["queue"] * 10000
    return value // road["cap"]


def cmd_query(city, tokens):
    if not parser.has_arity(tokens, 1):
        return ["ERR ARG"]
    road_id = tokens[1]
    if not parser.is_name(road_id):
        return ["ERR ARG"]
    road = city.road(road_id)
    if road is None:
        return ["ERR NOENT"]
    return [road_view(road)]
