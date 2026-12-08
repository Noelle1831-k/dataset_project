"""Line tokenizer plus typed decoders for the ThreatBlocker protocol."""

ALLOWED_ID_CHARS = "_-"


def split_line(line):
    """Return (command, raw_fields, error) for one stripped input line."""
    stripped = line.strip()
    if not stripped:
        return "", [], None
    parts = stripped.split()
    command = parts[0].upper()
    fields = []
    seen = {}
    for raw in parts[1:]:
        if "=" not in raw:
            return command, [], "ERR SYNTAX"
        key, value = raw.split("=", 1)
        word = "".join(ch for ch in key if ch.isalnum() or ch == "_")
        if not key or not value or word != key:
            return command, [], "ERR SYNTAX"
        key = key.lower()
        if key in seen:
            return command, [], "ERR SYNTAX"
        seen[key] = value
        fields.append((key, value))
    return command, fields, None


def field_map(fields):
    """Collapse a validated field list into a simple dictionary."""
    table = {}
    for key, value in fields:
        table[key] = value
    return table


def decode_int(value, low, high):
    """Strict unsigned integer decode with inclusive bounds."""
    if not value.isdigit():
        return None, "ERR BAD_ARG"
    number = int(value, 10)
    if number < low or number > high:
        return None, "ERR BAD_ARG"
    return number, None


def decode_enum(value, allowed):
    """Decode an uppercase enum member, normalising case."""
    token = value.upper()
    if token not in allowed:
        return None, "ERR BAD_ARG"
    return token, None


def check_id(value, low=1, high=24):
    """Validate a signal identifier: short and alphanumeric with -/_."""
    if len(value) < low or len(value) > high:
        return None, "ERR BAD_ARG"
    for ch in value:
        if not (ch.isalnum() or ch in ALLOWED_ID_CHARS):
            return None, "ERR BAD_ARG"
    return value, None


def parse_pair(fields, key):
    """Fetch one optional raw field value by key."""
    for name, value in fields:
        if name == key:
            return value
    return None
