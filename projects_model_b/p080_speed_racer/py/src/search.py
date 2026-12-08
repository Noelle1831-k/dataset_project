"""Predicate scans, deterministic multi-key sorting, and top-K leaderboards."""
from domain import VEHICLES
from lexer import parse_choice, parse_int, require_keys


def filter_rows(reg, args):
    """Render racers matching optional vehicle and effective-speed predicates."""
    if not require_keys(args, (), ("vehicle", "min_speed")):
        return ["ERR SYNTAX"]
    vehicle = None
    min_speed = None
    if "vehicle" in args:
        vehicle = parse_choice(args.get("vehicle"), VEHICLES)
        if vehicle is None:
            return ["ERR ARG"]
    if "min_speed" in args:
        min_speed = parse_int(args.get("min_speed"), 0, 120)
        if min_speed is None:
            return ["ERR ARG"]
    matches = []
    for racer in reg.all():
        speed, accel, handling = racer.effective()
        if vehicle is not None and racer.vehicle != vehicle:
            continue
        if min_speed is not None and speed < min_speed:
            continue
        matches.append("ROW id={} vehicle={} speed={} accel={} handling={} points={}".format(
            racer.racer_id, racer.vehicle, speed, accel, handling, racer.points))
    return ["FILTER count={}".format(len(matches))] + matches


def leaderboard(reg, top):
    """Sort by points desc, career best asc, then id; slice the requested prefix."""
    if top < 1:
        return ["ERR ARG"]
    entrants = reg.all()
    entrants.sort(key=lambda r: (-r.points, r.best_ms if r.best_ms > 0 else 10**9, r.racer_id))
    chosen = entrants[:top]
    lines = ["LEADERBOARD top={} count={}".format(top, len(chosen))]
    for rank, racer in enumerate(chosen, start=1):
        lines.append("LEAD rank={} id={} points={} races={} best_ms={}".format(
            rank, racer.racer_id, racer.points, racer.races, racer.best_ms))
    return lines
