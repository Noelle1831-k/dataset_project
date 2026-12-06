"""Tokenizer and scalar validators shared by every command handler."""

KINDS = ("PLANET", "MOON", "DWARF", "COMET", "ASTEROID")
METRICS = ("radius", "distance", "orbit", "year")
FIELDS = ("name", "kind", "parent", "orbit_days", "radius_km", "distance_km", "discovered")
INT_LIMIT = 1000000000000
ID_MAX = 24
NAME_MAX = 32


def tokenize(line):
    text = line.strip()
    if not text:
        return []
    return text.split()


def is_int_token(tok):
    if not tok:
        return False
    start = 1 if tok[0] in "+-" else 0
    if start >= len(tok):
        return False
    i = start
    while i < len(tok):
        ch = tok[i]
        if ch < "0" or ch > "9":
            return False
        i += 1
    return True


def parse_int(tok):
    value = int(tok)
    if value < -INT_LIMIT or value > INT_LIMIT:
        return None
    return value


def _is_ascii_alnum(ch):
    return ("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9")


def valid_id(value):
    if not value or len(value) > ID_MAX:
        return False
    for ch in value:
        if _is_ascii_alnum(ch) or ch == "_" or ch == "-":
            continue
        return False
    return True


def valid_name(value):
    if not value or len(value) > NAME_MAX:
        return False
    for ch in value:
        code = ord(ch)
        if code < 33 or code > 126:
            return False
    return True


def valid_kind(value):
    return value in KINDS


def valid_metric(value):
    return value in METRICS


def valid_field(value):
    return value in FIELDS


def metric_value(body, metric):
    if metric == "radius":
        return body.radius
    if metric == "distance":
        return body.distance
    if metric == "orbit":
        return body.orbit
    return body.discovered
