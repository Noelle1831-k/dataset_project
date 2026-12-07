"""Predicate filtering, multi-key ordering and top-K leaderboard queries."""

from lexer import FieldError, decode_flag, decode_int, decode_kind

SORT_KEYS = ("id", "orbit", "mass", "hazard")
KEY_FIELDS = ("kind", "min_orbit", "max_orbit", "min_hazard", "sort", "desc", "limit")
DEFAULT_LIMIT = 50


def _sort_value(body, key):
    """Return the comparable primary sort value for a body."""
    if key == "orbit":
        return body.orbit
    if key == "mass":
        return body.mass
    if key == "hazard":
        return body.hazard
    return body.body_id


def parse_filter(tokens):
    """Parse key=value pairs into a normalized filter specification."""
    spec = {
        "kind": None,
        "min_orbit": 0,
        "max_orbit": 100000,
        "min_hazard": 0,
        "sort": "id",
        "desc": 0,
        "limit": DEFAULT_LIMIT,
    }
    for token in tokens:
        if token.count("=") != 1:
            raise ValueError("ERR SYNTAX")
        key, raw = token.split("=")
        if key not in KEY_FIELDS:
            raise ValueError("ERR BAD_FIELD")
        if key == "kind":
            spec["kind"] = decode_kind(raw)
        elif key == "sort":
            if raw not in SORT_KEYS:
                raise ValueError("ERR BAD_VALUE")
            spec["sort"] = raw
        elif key == "desc":
            spec["desc"] = decode_flag(raw)
        elif key == "limit":
            spec["limit"] = decode_int(raw, 0, 50)
        elif key == "min_orbit":
            spec["min_orbit"] = decode_int(raw, 0, 100000)
        elif key == "max_orbit":
            spec["max_orbit"] = decode_int(raw, 0, 100000)
        else:
            spec["min_hazard"] = decode_int(raw, 0, 100)
    if spec["min_orbit"] > spec["max_orbit"]:
        raise ValueError("ERR BAD_ARG")
    return spec


def _matches(body, spec):
    """Return True when a body satisfies every active predicate."""
    if spec["kind"] is not None and body.kind != spec["kind"]:
        return False
    if body.orbit < spec["min_orbit"] or body.orbit > spec["max_orbit"]:
        return False
    if body.hazard < spec["min_hazard"]:
        return False
    return True


def run_filter(registry, tokens):
    """Execute a FILTER command and return its protocol lines."""
    try:
        spec = parse_filter(tokens)
    except FieldError as exc:
        return [exc.code]
    except ValueError as exc:
        return [str(exc)]
    rows = [body for body in registry.values() if _matches(body, spec)]
    matched = len(rows)
    rows.sort(key=lambda body: body.body_id)
    rows.sort(key=lambda body: _sort_value(body, spec["sort"]),
              reverse=bool(spec["desc"]))
    rows = rows[:spec["limit"]]
    lines = ["FILTER %d %d" % (matched, len(rows))]
    for body in rows:
        lines.append(body.row())
    return lines


def run_leaderboard(registry, tokens):
    """Execute a LEADERBOARD command over the composite body score."""
    if len(tokens) < 1:
        return ["ERR SYNTAX"]
    if len(tokens) > 2:
        return ["ERR SYNTAX"]
    try:
        top = decode_int(tokens[0], 1, 25)
    except FieldError as exc:
        return [exc.code]
    kind = None
    if len(tokens) == 2:
        if tokens[1].count("=") != 1:
            return ["ERR SYNTAX"]
        key, raw = tokens[1].split("=")
        if key != "kind":
            return ["ERR BAD_FIELD"]
        try:
            kind = decode_kind(raw)
        except FieldError as exc:
            return [exc.code]
    candidates = registry.values()
    if kind is not None:
        candidates = [body for body in candidates if body.kind == kind]
    candidates.sort(key=lambda body: body.body_id)
    candidates.sort(key=lambda body: body.score(), reverse=True)
    lines = []
    for pos, body in enumerate(candidates[:top], start=1):
        lines.append("RANK %d %s %d" % (pos, body.body_id, body.score()))
    return lines
