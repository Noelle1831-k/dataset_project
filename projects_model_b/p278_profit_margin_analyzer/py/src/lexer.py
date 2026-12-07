"""Line tokenizer and strict scalar decoders for the margin engine."""

MAX_INT_DIGITS = 19


def parse_line(line):
    """Split one protocol line into an upper-case command and key/value map."""
    text = line.strip()
    if not text:
        return "", {}, None
    parts = text.split()
    command = parts[0].upper()
    if "=" in command:
        return None, None, "ERR SYNTAX"
    params = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            return None, None, "ERR SYNTAX"
        key, value = token.split("=", 1)
        key = key.lower()
        if not key or not value:
            return None, None, "ERR SYNTAX"
        if any(not (ch.isalnum() or ch == "_") for ch in key):
            return None, None, "ERR SYNTAX"
        if key in params:
            return None, None, "ERR SYNTAX"
        params[key] = value
    return command, params, None


def ensure_keys(params, allowed):
    """Reject any key outside the command's explicit vocabulary."""
    for key in params:
        if key not in allowed:
            return "ERR ARG"
    return None


def parse_int(raw):
    """Decode a base-10 signed integer without accepting signs other than '-'."""
    if not raw:
        return None
    body = raw[1:] if raw[0] == "-" else raw
    if not body or not body.isdigit():
        return None
    if len(body) > MAX_INT_DIGITS:
        return None
    return int(raw, 10)


def read_int(params, key, default=None, required=False, minimum=None, maximum=None):
    """Read an integer with presence, range, and type checks."""
    if key not in params:
        if required:
            return None, "ERR ARG"
        return default, None
    value = parse_int(params[key])
    if value is None:
        return None, "ERR TYPE"
    if minimum is not None and value < minimum:
        return None, "ERR BOUNDS"
    if maximum is not None and value > maximum:
        return None, "ERR BOUNDS"
    return value, None


def read_choice(params, key, allowed, default=None):
    """Read a lower-case symbolic choice from a closed set."""
    if key not in params:
        return default, None
    value = params[key]
    if value not in allowed:
        return None, "ERR ARG"
    return value, None
