"""Line tokenizer and strict argument decoders for the exercise CLI."""

import re

INT_RE = re.compile(r"^-?[0-9]+$")
ID_RE = re.compile(r"^[A-Za-z0-9_-]+$")


def tokenize(line):
    """Split a protocol line into a command and key/value pairs."""
    parts = line.strip().split()
    if not parts:
        return None, None, None
    command = parts[0]
    if "=" in command or not ID_RE.match(command):
        return None, None, "ERR SYNTAX"
    args = {}
    for part in parts[1:]:
        if part.count("=") != 1:
            return None, None, "ERR SYNTAX"
        key, value = part.split("=", 1)
        if not key or not value or key in args:
            return None, None, "ERR SYNTAX"
        if not ID_RE.match(key) or not ID_RE.match(value):
            return None, None, "ERR SYNTAX"
        args[key] = value
    return command, args, None


def parse_int(args, key, required=False, default=0, low=None, high=None):
    """Decode one bounded decimal integer with a stable error code."""
    if key not in args:
        return (None, "ERR ARG") if required else (default, None)
    raw = args[key]
    if not INT_RE.match(raw):
        return None, "ERR ARG"
    try:
        value = int(raw, 10)
    except ValueError:
        return None, "ERR ARG"
    if low is not None and value < low:
        return None, "ERR RANGE"
    if high is not None and value > high:
        return None, "ERR RANGE"
    return value, None


def require_keys(args, allowed, required):
    """Reject unknown keys and report the first missing required key."""
    for key in args:
        if key not in allowed:
            return "ERR ARG"
    for key in required:
        if key not in args:
            return "ERR ARG"
    return None


def read_id(args, key, required=True):
    """Read a constrained identifier token."""
    raw = args.get(key)
    if raw is None:
        return (None, "ERR ARG") if required else (None, None)
    if not ID_RE.match(raw) or len(raw) > 32:
        return None, "ERR ARG"
    return raw, None
