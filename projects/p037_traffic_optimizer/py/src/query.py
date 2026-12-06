"""Filtering and ordered listing of outgoing road segments."""

from parser import argument_count, in_range, parse_ints
from store import MAX_NODE


def _row_key(road):
    return (road.congestion, road.accidents, road.distance, road.road_id)


def cmd_list(store, args):
    if not argument_count(args, 2):
        return "ERR ARGS"
    values = parse_ints(args)
    if values is None:
        return "ERR ARGS"
    node, max_congestion = values
    if not in_range(node, 1, MAX_NODE):
        return "ERR RANGE"
    if not in_range(max_congestion, 0, 10):
        return "ERR RANGE"
    matches = []
    for road in store.roads:
        if road.active and road.src == node and road.congestion <= max_congestion:
            matches.append(road)
    matches.sort(key=_row_key)
    lines = ["LIST " + str(len(matches))]
    for road in matches:
        lines.append(
            "ROAD "
            + str(road.road_id)
            + " "
            + str(road.dst)
            + " "
            + str(road.distance)
            + " "
            + str(road.speed)
            + " "
            + str(road.congestion)
            + " "
            + str(road.accidents)
        )
    return "\n".join(lines)
