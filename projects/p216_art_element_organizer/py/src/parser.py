"""Tokenization and validation helpers for the asset organizer protocol."""

MAX_WEIGHT = 10000
MAX_ID_LEN = 32
MAX_LABEL_LEN = 16
MAX_TAGS = 8


def tokenize(line):
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def parse_integer(token):
    """Return an integer or None; signs are accepted but bounded later."""
    if not token:
        return None
    start = 0
    if token[0] in "+-":
        start = 1
    if start == len(token):
        return None
    for index in range(start, len(token)):
        if token[index] < "0" or token[index] > "9":
            return None
    try:
        return int(token)
    except ValueError:
        return None


def valid_identifier(token, limit):
    if token is None or len(token) < 1 or len(token) > limit:
        return False
    for char in token:
        if char.isascii() and (char.isalnum() or char == "_" or char == "-"):
            continue
        return False
    return True


def parse_tags(raw):
    """Return (tags, error_code). An empty list is represented by '-'."""
    if raw == "-":
        return [], None
    parts = raw.split(",")
    if len(parts) > MAX_TAGS:
        return None, "RANGE"
    tags = []
    for part in parts:
        if not valid_identifier(part, MAX_LABEL_LEN):
            return None, "INPUT"
        if part in tags:
            return None, "DUP_TAG"
        tags.append(part)
    return tags, None


def parse_asset_fields(tokens, weight_index):
    """Validate id/category/weight/tags for ADD and UPDATE."""
    if len(tokens) != 4:
        return None, "ARGS"
    first, second, third, raw_tags = tokens
    if weight_index == 1:
        asset_id, category, weight_raw = first, second, third
    else:
        asset_id, weight_raw, category = first, second, third
    if not valid_identifier(asset_id, MAX_ID_LEN):
        return None, "INPUT"
    if not valid_identifier(category, MAX_LABEL_LEN):
        return None, "INPUT"
    weight = parse_integer(weight_raw)
    if weight is None:
        return None, "WEIGHT"
    if weight < 0 or weight > MAX_WEIGHT:
        return None, "RANGE"
    tags, error = parse_tags(raw_tags)
    if error is not None:
        return None, error
    return (asset_id, category, weight, tags), None
