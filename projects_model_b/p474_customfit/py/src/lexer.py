"""Line tokenizer and typed argument decoders for CustomFit."""

MAX_LINE = 512


def tokenize_line(text):
    """Split one input line; return (kind, command, args, code)."""
    line = text.strip()
    if not line:
        return ("blank", "", {}, "")
    if len(line) > MAX_LINE:
        return ("error", "", {}, "SYNTAX")
    parts = line.split()
    command = parts[0].upper()
    if not command.isalpha():
        return ("error", "", {}, "SYNTAX")
    args = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            return ("error", "", {}, "SYNTAX")
        key, value = token.split("=", 1)
        if not key or not value:
            return ("error", "", {}, "SYNTAX")
        key = key.lower()
        if key in args:
            return ("error", "", {}, "FIELD")
        args[key] = value
    return ("command", command, args, "")


def read_int(raw, low, high):
    """Decode a bounded decimal integer, returning (value, error)."""
    if raw is None:
        return (None, "VALUE")
    body = raw[1:] if raw.startswith("-") else raw
    if not body or not body.isdigit():
        return (None, "VALUE")
    try:
        value = int(raw, 10)
    except ValueError:
        return (None, "VALUE")
    if value < low or value > high:
        return (None, "VALUE")
    return (value, "")


def read_choice(raw, choices):
    """Decode one of a fixed set of lowercase tokens."""
    if raw is None:
        return (None, "VALUE")
    value = raw.lower()
    if value not in choices:
        return (None, "VALUE")
    return (value, "")


def valid_id(raw, limit=16):
    """Validate an ASCII identifier made of letters, digits, or underscore."""
    if raw is None or not raw or len(raw) > limit:
        return False
    for ch in raw:
        if not (ch.isalnum() or ch == "_"):
            return False
    return True
