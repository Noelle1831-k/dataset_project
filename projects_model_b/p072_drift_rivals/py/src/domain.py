"""Drift Rivals entities, setup invariants, and exact score arithmetic."""

from lexer import CommandError, identifier, parse_flag, parse_int, require

CARS = ("AE86", "S15", "RX7", "GT86", "SUPRA")
POWER_MIN, POWER_MAX = 1, 600
CONTROL_MIN, CONTROL_MAX = 1, 100
POINTS_MIN, POINTS_MAX = 0, 10000
COMBO_MIN, COMBO_MAX = 0, 200
FIELDS = ("power", "control")


def make_rival(options):
    """Build a fresh rival from a fully validated REGISTER option set."""
    require(options, ("id", "car", "power", "control"))
    rival_id = identifier(options["id"])
    car = options["car"].upper()
    if car not in CARS:
        raise CommandError("RANGE")
    power = parse_int(options["power"], POWER_MIN, POWER_MAX)
    control = parse_int(options["control"], CONTROL_MIN, CONTROL_MAX)
    return {
        "id": rival_id,
        "car": car,
        "power": power,
        "control": control,
        "runs": 0,
        "total": 0,
        "best": 0,
        "last": 0,
    }


def parse_run(options):
    """Validate RUN arguments and return their typed representation."""
    require(options, ("id", "points", "combo", "clean"))
    return {
        "id": identifier(options["id"]),
        "points": parse_int(options["points"], POINTS_MIN, POINTS_MAX),
        "combo": parse_int(options["combo"], COMBO_MIN, COMBO_MAX),
        "clean": parse_flag(options["clean"]),
    }


def parse_update(options):
    """Validate UPDATE arguments, including field-specific bounds."""
    require(options, ("id", "field", "value"))
    rival_id = identifier(options["id"])
    field = options["field"]
    if field not in FIELDS:
        raise CommandError("RANGE")
    if field == "power":
        value = parse_int(options["value"], POWER_MIN, POWER_MAX)
    else:
        value = parse_int(options["value"], CONTROL_MIN, CONTROL_MAX)
    return rival_id, field, value


def score_run(points, combo, control, clean):
    """Compute a deterministic score using only non-negative floor division."""
    multiplier = 100 + combo + control // 10 + (20 if clean else 0)
    return points * multiplier // 100


def note_run(rival, points, combo, clean):
    """Apply one run to a rival and return the resulting run score."""
    score = score_run(points, combo, rival["control"], clean)
    rival["runs"] += 1
    rival["total"] += score
    rival["last"] = score
    if score > rival["best"]:
        rival["best"] = score
    return score
