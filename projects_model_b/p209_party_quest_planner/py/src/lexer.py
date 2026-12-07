"""Line tokenization and scalar decoding for the quest planner."""
import re

INT_PATTERN = re.compile(r"[+-]?[0-9]+")
TOKEN_PATTERN = re.compile(r"[A-Za-z0-9_-]+")


def split_command(line):
    """Return a command dictionary, or an error dictionary for syntax faults."""
    parts = line.strip().split()
    if not parts:
        return None
    command = parts[0].upper()
    args = {}
    for item in parts[1:]:
        if item.count("=") != 1:
            return {"cmd": command, "args": args, "error": "SYNTAX"}
        key, value = item.split("=", 1)
        key = key.lower()
        if key == "" or value == "" or key in args:
            return {"cmd": command, "args": args, "error": "SYNTAX"}
        args[key] = value
    return {"cmd": command, "args": args, "error": None}


def decode_int(raw, low, high):
    """Strictly parse a bounded decimal integer and return (value, error)."""
    if not isinstance(raw, str) or INT_PATTERN.fullmatch(raw) is None:
        return 0, "BAD_ARG"
    value = int(raw)
    if value < low or value > high:
        return 0, "BAD_ARG"
    return value, None


def decode_token(raw, max_len=24):
    """Validate an identifier-like token and canonicalize it to uppercase."""
    if not isinstance(raw, str) or len(raw) > max_len:
        return "", "BAD_ARG"
    if TOKEN_PATTERN.fullmatch(raw) is None:
        return "", "BAD_ARG"
    return raw.upper(), None


def decode_role(raw):
    """Validate a party role, preserving its lowercase canonical spelling."""
    if not isinstance(raw, str):
        return "", "BAD_ARG"
    role = raw.lower()
    if role not in ("tank", "healer", "dps", "support"):
        return "", "BAD_ARG"
    return role, None


def exact_keys(args, required):
    """Check that a command supplied exactly the expected key collection."""
    if set(args.keys()) != set(required):
        return "SYNTAX"
    return None


def optional_keys(args, required, optional):
    """Check keys for a command whose trailing filters are optional."""
    allowed = set(required) | set(optional)
    if not set(required).issubset(args.keys()):
        return "SYNTAX"
    if not set(args.keys()).issubset(allowed):
        return "SYNTAX"
    return None
