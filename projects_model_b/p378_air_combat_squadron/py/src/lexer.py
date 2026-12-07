"""Line tokenization and typed argument decoding for the squadron CLI."""

ROLE_NAMES = ("FIGHTER", "INTERCEPTOR", "BOMBER")
STATUS_NAMES = ("ACTIVE", "DAMAGED", "DOWN")
_FIELD_KEYS = ("role", "status", "min_score")


def tokenize(line):
    """Split a command line on whitespace."""
    return line.strip().split()


def parse_int(token, low, high):
    """Decode one bounded base-10 integer, or raise ValueError."""
    if not token or token[0] == "+":
        raise ValueError("integer")
    try:
        value = int(token, 10)
    except ValueError:
        raise ValueError("integer")
    if value < low or value > high:
        raise ValueError("range")
    return value


def parse_ident(token):
    """Validate and canonicalize an aircraft identifier."""
    if not 1 <= len(token) <= 8:
        raise ValueError("ident")
    if any(not (c.isalnum() or c in "_-") for c in token):
        raise ValueError("ident")
    return token.upper()


def parse_role(token):
    """Decode a role name case-insensitively."""
    role = token.upper()
    if role not in ROLE_NAMES:
        raise ValueError("role")
    return role


def parse_status(token):
    """Decode an aircraft status name."""
    status = token.upper()
    if status not in STATUS_NAMES:
        raise ValueError("status")
    return status


def parse_filter(tokens):
    """Decode FILTER key=value fields, rejecting repeats and unknown keys."""
    fields = {}
    for token in tokens:
        if token.count("=") != 1:
            raise ValueError("field")
        key, value = token.split("=")
        if key not in _FIELD_KEYS or key in fields:
            raise ValueError("field")
        if key == "role":
            fields[key] = parse_role(value)
        elif key == "status":
            fields[key] = parse_status(value)
        else:
            fields[key] = parse_int(value, 0, 10**9)
    if not fields:
        raise ValueError("field")
    return fields
