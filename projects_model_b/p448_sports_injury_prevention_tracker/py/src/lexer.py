"""Tokenization and primitive validation for the injury tracker protocol."""
from domain import SPORTS, is_token


def parse_line(line):
    """Split one protocol line into a command and a key/value dictionary."""
    text = line.strip()
    if text == "":
        return "BLANK", {}, None
    parts = text.split()
    command = parts[0].upper()
    args = {}
    for part in parts[1:]:
        if "=" not in part:
            return command, {}, "SYNTAX"
        key, value = part.split("=", 1)
        key = key.lower()
        if key == "" or value == "" or key in args:
            return command, {}, "SYNTAX"
        args[key] = value
    return command, args, None


def unknown_args(args, allowed):
    """Return the first argument name outside an allowed set."""
    for key in args:
        if key not in allowed:
            return key
    return None


def as_int(args, key, low, high, required=True):
    """Decode a bounded decimal integer, rejecting signs and non-digits."""
    if key not in args:
        return (None, "MISSING_ARG") if required else (None, None)
    raw = args[key]
    if not raw.isdigit():
        return None, "BAD_INT"
    value = int(raw)
    if value < low or value > high:
        return None, "BAD_RANGE"
    return value, None


def as_sport(args):
    """Validate and return a canonical sport selector."""
    value = args.get("sport")
    if value is None:
        return None, "MISSING_ARG"
    value = value.lower()
    if value not in SPORTS:
        return None, "BAD_SPORT"
    return value, None


def as_token(args, key):
    """Validate a compact identifier-like token."""
    value = args.get(key)
    if value is None:
        return None, "MISSING_ARG"
    if not is_token(value):
        return None, "BAD_TOKEN"
    return value, None
