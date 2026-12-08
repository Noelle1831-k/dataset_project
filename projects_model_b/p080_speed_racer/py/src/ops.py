"""Policy-bearing stateful operations for registration, tuning, and races."""
from domain import SETUPS, VEHICLES, WEATHERS, TRACKS, build_racer
from lexer import parse_choice, parse_int, require_keys, valid_id
from metrics import simulate


def register(reg, args):
    """Validate a new racer and insert it into the registry."""
    if not require_keys(args, ("id", "vehicle", "speed", "accel", "handling")):
        return ["ERR SYNTAX"]
    racer_id = valid_id(args.get("id"))
    vehicle = parse_choice(args.get("vehicle"), VEHICLES)
    speed = parse_int(args.get("speed"), 1, 100)
    accel = parse_int(args.get("accel"), 1, 100)
    handling = parse_int(args.get("handling"), 1, 100)
    if racer_id is None or vehicle is None or min(speed or 0, accel or 0, handling or 0) < 1:
        return ["ERR ARG"]
    racer = build_racer(racer_id, vehicle, speed, accel, handling)
    if racer is None:
        return ["ERR ARG"]
    if not reg.add(racer):
        return ["ERR EXISTS"]
    return ["OK REGISTERED {} {}".format(racer_id, vehicle)]


def tune(reg, args):
    """Replace one racer's setup while preserving career aggregates."""
    if not require_keys(args, ("id", "setup")):
        return ["ERR SYNTAX"]
    racer_id = valid_id(args.get("id"))
    setup = parse_choice(args.get("setup"), SETUPS)
    if racer_id is None or setup is None:
        return ["ERR ARG"]
    racer = reg.get(racer_id)
    if racer is None:
        return ["ERR NOT_FOUND"]
    racer.setup = setup
    return ["OK TUNED {} {}".format(racer_id, setup)]


def race(reg, args):
    """Simulate one deterministic event, rank all entrants, and award points."""
    if not require_keys(args, ("track", "weather")):
        return ["ERR SYNTAX"]
    track = parse_choice(args.get("track"), TRACKS)
    weather = parse_choice(args.get("weather"), WEATHERS)
    if track is None or weather is None:
        return ["ERR ARG"]
    entrants = reg.all()
    if not entrants:
        return ["ERR EMPTY"]
    results = []
    for racer in entrants:
        results.append((simulate(racer, track, weather), racer.racer_id))
    results.sort(key=lambda pair: (pair[0], pair[1]))
    lines = ["RACE {} {}".format(track, weather)]
    n = len(results)
    for place, (elapsed, racer_id) in enumerate(results, start=1):
        racer = reg.get(racer_id)
        gain = (n - place) * 10
        if place == 1:
            gain += 20
        racer.points += gain
        racer.races += 1
        if racer.best_ms == 0 or elapsed < racer.best_ms:
            racer.best_ms = elapsed
        lines.append("RANK {} {} {} {}".format(place, racer_id, elapsed, gain))
    winner = results[0][1]
    lines.append("SUMMARY racers={} winner={} best_ms={}".format(
        n, winner, results[0][0]))
    return lines
