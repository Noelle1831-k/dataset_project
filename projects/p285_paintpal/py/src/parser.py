"""Strict token and field validation for the PaintPal line protocol."""

BRUSHES = ("PENCIL", "AIRBRUSH", "MARKER", "SPRAY")
BLENDS = ("NORMAL", "MULTIPLY", "SCREEN", "OVERLAY")
FIELDS = ("layer", "x", "y", "w", "h", "color", "brush", "size", "opacity", "blend")
MAX_ID = 24


def tokenize(line):
    return line.strip().split()


def parse_uint(token):
    if not token or not token.isdigit():
        return None
    return int(token)


def valid_id(token):
    if not token or len(token) > MAX_ID:
        return False
    for ch in token:
        if not (ch.isalnum() or ch == "_"):
            return False
    return True


def valid_color(token):
    if len(token) != 7 or token[0] != "#":
        return False
    for ch in token[1:]:
        if not (("0" <= ch <= "9") or ("a" <= ch <= "f") or ("A" <= ch <= "F")):
            return False
    return True


def int_in(token, low, high):
    value = parse_uint(token)
    if value is None:
        return None, "ERR NUMBER"
    if value < low or value > high:
        return None, "ERR RANGE"
    return value, None


def parse_stroke(args):
    if len(args) != 11:
        return None, "ERR SYNTAX"
    ident = args[0]
    if not valid_id(ident):
        return None, "ERR ID"
    layer, err = int_in(args[1], 0, 31)
    if err:
        return None, err
    x, err = int_in(args[2], 0, 10000)
    if err:
        return None, err
    y, err = int_in(args[3], 0, 10000)
    if err:
        return None, err
    w, err = int_in(args[4], 1, 10000)
    if err:
        return None, err
    h, err = int_in(args[5], 1, 10000)
    if err:
        return None, err
    color = args[6]
    if not valid_color(color):
        return None, "ERR COLOR"
    brush = args[7]
    if brush not in BRUSHES:
        return None, "ERR VALUE"
    size, err = int_in(args[8], 1, 200)
    if err:
        return None, err
    opacity, err = int_in(args[9], 0, 100)
    if err:
        return None, err
    blend = args[10]
    if blend not in BLENDS:
        return None, "ERR VALUE"
    item = {
        "id": ident, "layer": layer, "x": x, "y": y, "w": w, "h": h,
        "color": color, "brush": brush, "size": size,
        "opacity": opacity, "blend": blend,
    }
    return item, None


def parse_modify(args):
    if len(args) != 3:
        return None, None, "ERR SYNTAX"
    ident, field, token = args
    if field not in FIELDS:
        return None, None, "ERR FIELD"
    if field == "color":
        if not valid_color(token):
            return None, None, "ERR COLOR"
        return ident, token, None
    if field == "brush":
        if token not in BRUSHES:
            return None, None, "ERR VALUE"
        return ident, token, None
    if field == "blend":
        if token not in BLENDS:
            return None, None, "ERR VALUE"
        return ident, token, None
    low, high = 0, 10000
    if field == "layer":
        low, high = 0, 31
    elif field in ("w", "h"):
        low, high = 1, 10000
    elif field == "size":
        low, high = 1, 200
    elif field == "opacity":
        low, high = 0, 100
    value, err = int_in(token, low, high)
    if err:
        return None, None, err
    return ident, value, None


def parse_filter_layer(token):
    if token == "ALL":
        return -1, None
    return int_in(token, 0, 31)


def parse_filter_blend(token):
    if token == "ALL":
        return "ALL", None
    if token not in BLENDS:
        return None, "ERR VALUE"
    return token, None
