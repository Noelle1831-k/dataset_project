"""Token, integer, mode, and route-field parsing helpers."""

MODES = {"WALK": 0, "BIKE": 15, "BUS": 40, "CAR": 80}
FIELDS = ("MODE", "ORIGIN", "DEST", "DIST", "MINUTES", "COST", "TRAFFIC")
LIMITS = {
    "DIST": (1, 1000000),
    "MINUTES": (1, 10000),
    "COST": (0, 1000000),
    "TRAFFIC": (0, 100),
}


def valid_token(text):
    if len(text) < 1 or len(text) > 24:
        return False
    for ch in text:
        if not (ch.isalnum() or ch == "_" or ch == "-"):
            return False
    return True


def parse_int(text):
    if not text:
        return None
    start = 1 if text[0] in "+-" else 0
    if start == len(text):
        return None
    for ch in text[start:]:
        if ch < "0" or ch > "9":
            return None
    value = int(text)
    if value < -1000000000000 or value > 1000000000000:
        return None
    return value


def parse_bounded(text, low, high):
    value = parse_int(text)
    if value is None:
        return (False, 0, "ARG")
    if value < low or value > high:
        return (False, 0, "RANGE")
    return (True, value, "")


def mode_code(text):
    return MODES.get(text.upper(), -1)


def mode_ok(text):
    return text == "*" or text.upper() in MODES


def field_name(text):
    name = text.upper()
    return name if name in FIELDS else ""


def parse_route_args(args):
    if len(args) != 8:
        return (None, "SYNTAX")
    rid, mode, origin, dest, dist, minutes, cost, traffic = args
    if not valid_token(rid) or not valid_token(origin) or not valid_token(dest):
        return (None, "ARG")
    if mode_code(mode) < 0:
        return (None, "MODE")
    numeric = (("DIST", dist), ("MINUTES", minutes),
               ("COST", cost), ("TRAFFIC", traffic))
    values = {}
    for name, token in numeric:
        ok, value, code = parse_bounded(token, *LIMITS[name])
        if not ok:
            return (None, code)
        values[name] = value
    return ({
        "id": rid, "mode": mode.upper(), "origin": origin, "dest": dest,
        "dist": values["DIST"], "minutes": values["MINUTES"],
        "cost": values["COST"], "traffic": values["TRAFFIC"],
    }, "")
