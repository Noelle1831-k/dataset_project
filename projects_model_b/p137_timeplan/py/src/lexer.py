"""Tokenization and primitive decoders for the TimePlan protocol."""
MAX_ID_LEN = 16
MAX_TITLE_LEN = 24
NAME_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")


def split_line(line):
    """Split one protocol line into whitespace-free tokens."""
    return line.strip().split()


def valid_name(value, limit):
    """Accept only short ASCII names made of letters, digits, '_' and '-'."""
    if len(value) == 0 or len(value) > limit:
        return False
    for ch in value:
        if ch not in NAME_CHARS:
            return False
    return True


def parse_fields(tokens):
    """Decode key=value tokens; return None for malformed or repeated keys."""
    fields = {}
    for tok in tokens:
        if "=" not in tok:
            return None
        key, value = tok.split("=", 1)
        if key == "" or value == "" or key in fields:
            return None
        fields[key] = value
    return fields


def decode_int(raw, low, high):
    """Parse a bounded base-10 integer without relying on float behavior."""
    if raw is None or len(raw) == 0 or len(raw) > 12:
        return None
    body = raw[1:] if raw[0] == "-" else raw
    if len(body) == 0:
        return None
    for ch in body:
        if not ("0" <= ch <= "9"):
            return None
    value = int(raw)
    if value < low or value > high:
        return None
    return value


def require(fields, names):
    """Check that every required key is present."""
    for name in names:
        if name not in fields:
            return False
    return True


def unknown_keys(fields, allowed):
    """Detect keys outside an explicit allow-list."""
    for key in fields:
        if key not in allowed:
            return True
    return False
