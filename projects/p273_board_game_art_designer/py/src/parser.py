"""Strict token and integer parsing for the art studio protocol."""

KINDS = ("board", "card", "token")
MAX_ID = 1000000
MAX_NAME = 32


def parse_int(text):
    if text is None or text == "":
        return None
    start = 0
    if text[0] == "+" or text[0] == "-":
        start = 1
    if start >= len(text):
        return None
    for i in range(start, len(text)):
        if text[i] < "0" or text[i] > "9":
            return None
    value = int(text)
    if value < -1000000000 or value > 1000000000:
        return None
    return value


def in_range(value, low, high):
    if value is None:
        return False
    return low <= value <= high


def normalize_kind(text):
    value = text.lower()
    if value in KINDS:
        return value
    return None


def valid_name(text):
    if not text or len(text) > MAX_NAME:
        return False
    for ch in text:
        if ch.isalnum() or ch == "_" or ch == "-":
            continue
        return False
    return True


def failure(code):
    return None, "ERR " + code


def parse_add(args):
    if len(args) != 6:
        return failure("SYNTAX")
    asset_id = parse_int(args[0])
    if not in_range(asset_id, 1, MAX_ID):
        return failure("ID")
    kind = normalize_kind(args[1])
    if kind is None:
        return failure("KIND")
    if not valid_name(args[2]):
        return failure("ARG")
    palette = parse_int(args[3])
    complexity = parse_int(args[4])
    layer = parse_int(args[5])
    if not in_range(palette, 1, 8):
        return failure("ARG")
    if not in_range(complexity, 0, 100):
        return failure("ARG")
    if not in_range(layer, 0, 5):
        return failure("ARG")
    record = {
        "id": asset_id,
        "kind": kind,
        "name": args[2],
        "palette": palette,
        "complexity": complexity,
        "layer": layer,
    }
    return record, None


def parse_update(args):
    if len(args) != 4:
        return failure("SYNTAX")
    asset_id = parse_int(args[0])
    if not in_range(asset_id, 1, MAX_ID):
        return failure("ID")
    palette = parse_int(args[1])
    complexity = parse_int(args[2])
    layer = parse_int(args[3])
    if not in_range(palette, 1, 8):
        return failure("ARG")
    if not in_range(complexity, 0, 100):
        return failure("ARG")
    if not in_range(layer, 0, 5):
        return failure("ARG")
    return (asset_id, palette, complexity, layer), None


def parse_query(args):
    if len(args) != 3:
        return failure("SYNTAX")
    kind = "all" if args[0].lower() == "all" else normalize_kind(args[0])
    if kind is None:
        return failure("KIND")
    low = parse_int(args[1])
    high = parse_int(args[2])
    if not in_range(low, 0, 100) or not in_range(high, 0, 5):
        return failure("ARG")
    return (kind, low, high), None


def parse_rank(args):
    if len(args) != 2:
        return failure("SYNTAX")
    kind = "all" if args[0].lower() == "all" else normalize_kind(args[0])
    if kind is None:
        return failure("KIND")
    limit = parse_int(args[1])
    if not in_range(limit, 1, 128):
        return failure("ARG")
    return (kind, limit), None


def parse_undo(args):
    if len(args) != 1:
        return failure("SYNTAX")
    count = parse_int(args[0])
    if count is None:
        return failure("SYNTAX")
    if count <= 0:
        return failure("ARG")
    return count, None
