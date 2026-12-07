"""Line protocol tokenizer with strict argument decoding."""

INT_MIN = -2000000000
INT_MAX = 2000000000


def decode_int(raw):
    """Decode a canonical signed decimal integer."""
    if not raw:
        return None
    body = raw[1:] if raw[0] in "+-" else raw
    if not body or not body.isdigit():
        return None
    if len(body) > 10:
        return None
    value = int(raw)
    if value < INT_MIN or value > INT_MAX:
        return None
    return value


def parse_line(line):
    """Return (command, args) or (None, code) for a malformed line."""
    text = line.strip()
    if not text:
        return "BLANK", {}
    parts = text.split()
    command = parts[0]
    if command in ("EXIT", "QUIT"):
        return (command, {}) if len(parts) == 1 else (None, "SYNTAX")
    args = {}
    for item in parts[1:]:
        if item.count("=") != 1:
            return None, "SYNTAX"
        key, value = item.split("=", 1)
        if not key or not value or key in args:
            return None, "SYNTAX"
        args[key] = value
    return command, args


def require(args, keys):
    """Validate required key presence and return a missing-key code."""
    for key in keys:
        if key not in args:
            return "SYNTAX"
    return None


def positive(args, key, maximum=2000000000):
    """Decode a required positive integer argument."""
    value = decode_int(args.get(key, ""))
    if value is None or value <= 0 or value > maximum:
        return None
    return value


def nonnegative(args, key, maximum=2000000000):
    """Decode a required non-negative integer argument."""
    value = decode_int(args.get(key, ""))
    if value is None or value < 0 or value > maximum:
        return None
    return value
