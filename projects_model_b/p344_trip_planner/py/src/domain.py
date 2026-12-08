"""Route entity, protocol constants, builders and invariant checks."""
from dataclasses import dataclass
from lexer import is_identifier, parse_int, parse_fields

MODES = ("CAR", "BUS", "TRAIN", "BIKE", "WALK", "FERRY")
MODE_PENALTY = {"CAR": 500, "BUS": 200, "TRAIN": 100,
                "BIKE": 0, "WALK": 50, "FERRY": 300}
BOUNDS = {"distance": (1, 100000), "duration": (1, 100000),
          "cost": (0, 10000000), "transfers": (0, 20)}
NUMERIC_UPDATE_BOUNDS = dict(BOUNDS)


@dataclass
class Route:
    """Immutable registered route record."""
    route_id: str
    origin: str
    destination: str
    distance: int
    duration: int
    cost: int
    mode: str
    transfers: int

    def record(self):
        return {"id": self.route_id, "from": self.origin, "to": self.destination,
                "km": self.distance, "min": self.duration, "cost": self.cost,
                "mode": self.mode, "xfers": self.transfers}

    def score(self):
        raw = (10000 - 4 * self.duration - self.cost // 50
               - 180 * self.transfers - MODE_PENALTY[self.mode])
        return max(0, min(10000, raw))


def build_route(tokens):
    """Validate REGISTER operands and construct a Route."""
    if len(tokens) != 8:
        return None
    route_id, origin, destination, distance, duration, cost, mode, transfers = tokens
    if not all(is_identifier(x) for x in (route_id, origin, destination)):
        return None
    nums = [parse_int(distance, 1, 100000), parse_int(duration, 1, 100000),
            parse_int(cost, 0, 10000000), parse_int(transfers, 0, 20)]
    if any(x is None for x in nums) or mode not in MODES:
        return None
    return Route(route_id, origin, destination, nums[0], nums[1], nums[2], mode, nums[3])


def build_update(tokens):
    """Validate UPDATE operands, returning (id, fields) or None."""
    if len(tokens) < 2 or not is_identifier(tokens[0]):
        return None
    fields = {}
    for token in tokens[1:]:
        if "=" not in token:
            return None
        key, raw = token.split("=", 1)
        if key in fields:
            return None
        if key == "mode":
            if raw not in MODES:
                return None
            fields[key] = raw
        elif key in NUMERIC_UPDATE_BOUNDS:
            value = parse_int(raw, *NUMERIC_UPDATE_BOUNDS[key])
            if value is None:
                return None
            fields[key] = value
        else:
            return None
    return (tokens[0], fields) if fields else None


def apply_update(route, fields):
    """Return a new Route with validated field replacements."""
    data = route.record()
    names = {"distance": "km", "duration": "min", "cost": "cost",
             "transfers": "xfers", "mode": "mode"}
    for key, value in fields.items():
        data[names[key]] = value
    return Route(route.route_id, data["from"], data["to"], data["km"], data["min"],
                 data["cost"], data["mode"], data["xfers"])
