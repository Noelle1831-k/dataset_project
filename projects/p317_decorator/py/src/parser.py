"""Tokenization and strict scalar validation for the Decorator protocol."""

KINDS = ("border", "frame", "ornament", "pattern")
MAX_ID = 20
MAX_COLOR = 16


def tokenize(line):
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def is_ident(text):
    if len(text) < 1 or len(text) > MAX_ID:
        return False
    for ch in text:
        if not (ch.isalnum() or ch == "_"):
            return False
        if ord(ch) > 127:
            return False
    return True


def is_color(text):
    if len(text) < 1 or len(text) > MAX_COLOR:
        return False
    for ch in text:
        if ch < "a" or ch > "z":
            return False
    return True


def parse_int(text, low, high):
    if len(text) == 0:
        return None
    pos = 0
    sign = 1
    if text[0] == "-" or text[0] == "+":
        sign = -1 if text[0] == "-" else 1
        pos = 1
    if pos >= len(text):
        return None
    value = 0
    while pos < len(text):
        ch = text[pos]
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        pos += 1
    value = sign * value
    if value < low or value > high:
        return None
    return value


def parse_mutation(fields):
    """Return (command, args) or an error-code string."""
    command = fields[0]
    if command == "DEF":
        if len(fields) != 6:
            return "ARGS"
        ident, kind, width, height, color = fields[1:]
        if not is_ident(ident) or not is_color(color):
            return "FORMAT"
        if kind not in KINDS:
            return "KIND"
        w = parse_int(width, 1, 1000)
        h = parse_int(height, 1, 1000)
        if w is None or h is None:
            return "RANGE"
        return command, (ident, kind, w, h, color)
    if command == "ADD":
        if len(fields) != 6:
            return "ARGS"
        deco, asset = fields[1], fields[2]
        if not is_ident(deco) or not is_ident(asset):
            return "FORMAT"
        x = parse_int(fields[3], 0, 1000000)
        y = parse_int(fields[4], 0, 1000000)
        scale = parse_int(fields[5], 1, 10)
        if x is None or y is None or scale is None:
            return "RANGE"
        return command, (deco, asset, x, y, scale)
    if command == "MOVE":
        if len(fields) != 4:
            return "ARGS"
        deco = fields[1]
        if not is_ident(deco):
            return "FORMAT"
        x = parse_int(fields[2], 0, 1000000)
        y = parse_int(fields[3], 0, 1000000)
        if x is None or y is None:
            return "RANGE"
        return command, (deco, x, y)
    if command == "SCALE":
        if len(fields) != 3:
            return "ARGS"
        if not is_ident(fields[1]):
            return "FORMAT"
        scale = parse_int(fields[2], 1, 10)
        if scale is None:
            return "RANGE"
        return command, (fields[1], scale)
    if command == "DEL":
        if len(fields) != 2:
            return "ARGS"
        if not is_ident(fields[1]):
            return "FORMAT"
        return command, (fields[1],)
    if command == "UNDO":
        if len(fields) != 2:
            return "ARGS"
        count = parse_int(fields[1], 1, 1000000)
        if count is None:
            return "RANGE"
        return command, (count,)
    if command == "QUERY":
        return parse_query(fields)
    return "CMD"


def parse_query(fields):
    if len(fields) < 2:
        return "ARGS"
    sub = fields[1]
    if sub == "list" and len(fields) == 2:
        return "QUERY", ("list",)
    if sub == "stats" and len(fields) == 2:
        return "QUERY", ("stats",)
    if sub == "find" and len(fields) == 3 and is_ident(fields[2]):
        return "QUERY", ("find", fields[2])
    if sub == "filter" and len(fields) == 4:
        field, value = fields[2], fields[3]
        if field not in ("kind", "color", "asset"):
            return "FIELD"
        return "QUERY", ("filter", field, value)
    if sub == "box" and len(fields) == 6:
        coords = []
        for text in fields[2:]:
            value = parse_int(text, 0, 1000000)
            if value is None:
                return "RANGE"
            coords.append(value)
        if coords[0] > coords[2] or coords[1] > coords[3]:
            return "RANGE"
        return "QUERY", ("box", coords[0], coords[1], coords[2], coords[3])
    if sub == "top" and len(fields) in (3, 4):
        k = parse_int(fields[2], 1, 1000000)
        if k is None:
            return "RANGE"
        if len(fields) == 3:
            return "QUERY", ("top", k, "")
        kind = fields[3]
        if kind not in KINDS:
            return "KIND"
        return "QUERY", ("top", k, kind)
    if sub == "hist" and len(fields) == 3 and fields[2] in ("kind", "color"):
        return "QUERY", ("hist", fields[2])
    return "ARGS"
