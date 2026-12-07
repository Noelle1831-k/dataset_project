"""Deterministic multi-key race ordering and top-K presentation."""

from parser import parse_int


def rank_key(vehicle):
    return (-vehicle.progress, vehicle.finish_time, vehicle.damage, vehicle.vid)


def rank_vehicles(race, limit=None):
    ordered = list(race.all_vehicles())
    ordered.sort(key=rank_key)
    if limit is None:
        return ordered
    return ordered[:limit]


def format_rank(race, args):
    if len(args) > 1:
        return "ERR ARG_COUNT"
    limit = None
    if len(args) == 1:
        parsed = parse_int(args[0], -1000000, 1000000)
        if parsed is None:
            return "ERR TYPE"
        if parsed < 1 or parsed > 64:
            return "ERR RANGE"
        limit = parsed
    ordered = rank_vehicles(race, limit)
    total = len(race.vehicles)
    lines = ["RANK %d %d" % (len(ordered), total)]
    position = 1
    for vehicle in ordered:
        finished = 1 if vehicle.finished else 0
        lines.append("RANK %d %s %d %d %d %d %d" % (
            position, vehicle.vid, vehicle.progress, vehicle.fuel,
            vehicle.damage, finished, vehicle.finish_time,
        ))
        position += 1
    return "\n".join(lines)
