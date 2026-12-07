"""Route entity, validation invariants, and efficiency scoring."""
from dataclasses import dataclass, replace
from lexer import CliError, parse_id, parse_int, parse_mode

MODES = ("BUS", "METRO", "TRAM", "RAIL")
REGISTER_KEYS = ("id", "mode", "distance", "minutes", "fare", "transfers", "comfort")
UPDATE_KEYS = ("mode", "distance", "minutes", "fare", "transfers", "comfort")

@dataclass
class Route:
    """Immutable route record used by the registry."""
    id: str
    mode: str
    distance: int
    minutes: int
    fare: int
    transfers: int
    comfort: int

def score_route(route):
    """Compute the deterministic integer efficiency score."""
    raw = (10000 - route.distance * 6 - route.minutes * 4
           - route.fare // 8 - route.transfers * 250 + route.comfort * 20)
    return max(0, min(20000, raw))

def _bounded(fields, key, low, high):
    if key not in fields:
        raise CliError("ERR_ARG")
    return parse_int(fields[key], low, high)

def build_route(fields):
    """Build a route after validating every invariant."""
    mode = parse_mode(fields["mode"])
    if mode not in MODES:
        raise CliError("ERR_ARG")
    return Route(parse_id(fields["id"]), mode,
                 _bounded(fields, "distance", 1, 1000),
                 _bounded(fields, "minutes", 1, 1440),
                 _bounded(fields, "fare", 0, 100000),
                 _bounded(fields, "transfers", 0, 10),
                 _bounded(fields, "comfort", 0, 100))

def update_route(route, fields):
    """Validate and apply a partial attribute update."""
    if not fields:
        raise CliError("ERR_ARG")
    values = {}
    if "mode" in fields:
        mode = parse_mode(fields["mode"])
        if mode not in MODES:
            raise CliError("ERR_ARG")
        values["mode"] = mode
    for key, low, high in (("distance", 1, 1000), ("minutes", 1, 1440),
                           ("fare", 0, 100000), ("transfers", 0, 10),
                           ("comfort", 0, 100)):
        if key in fields:
            values[key] = parse_int(fields[key], low, high)
    return replace(route, **values)
