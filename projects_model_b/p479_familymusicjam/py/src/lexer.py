"""Line tokenizer, argument decoder and bounds validators for the jam CLI."""

MAX_ABS = 1000000000
SYNTAX = "SYNTAX"
BAD_ARG = "BAD_ARG"

ALLOWED = {
    "REGISTER": ("id", "member", "instrument", "tempo", "bars", "level"),
    "UPDATE": ("id", "field", "value"),
    "REMOVE": ("id",),
    "ROLLBACK": ("n",),
    "FILTER": ("instrument", "minlevel", "maxtempo", "sort"),
    "LEADERBOARD": ("k",),
    "REPORT": (),
    "INSPECT": ("id",),
    "EXIT": (),
    "QUIT": (),
}

REQUIRED = {
    "REGISTER": ("id", "member", "instrument", "tempo", "bars", "level"),
    "UPDATE": ("id", "field", "value"),
    "REMOVE": ("id",),
    "ROLLBACK": ("n",),
    "FILTER": ("instrument",),
    "LEADERBOARD": ("k",),
    "REPORT": (),
    "INSPECT": ("id",),
    "EXIT": (),
    "QUIT": (),
}

NAME_CHARS = frozenset("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")


def is_name(text, limit=16):
    """True when text is a 1..limit char identifier of letters, digits, _ or -."""
    if not text or len(text) > limit:
        return False
    return all(ch in NAME_CHARS for ch in text)


def to_int(raw, lo, hi):
    """Parse a bounded decimal integer, returning (value, error)."""
    body = raw
    if body[:1] in ("+", "-"):
        body = body[1:]
    if not body or len(body) > 10:
        return 0, BAD_ARG
    for ch in body:
        if ch not in "0123456789":
            return 0, BAD_ARG
    value = int(raw)
    if value < -MAX_ABS or value > MAX_ABS or value < lo or value > hi:
        return 0, BAD_ARG
    return value, None


def split_line(line):
    """Split one input line into (upper-case command, argument tokens, error)."""
    tokens = line.split()
    if not tokens:
        return None, [], None
    head = tokens[0]
    if "=" in head:
        return None, [], SYNTAX
    return head.upper(), tokens[1:], None


def decode_args(tokens, allowed, required):
    """Validate key=value tokens against an allowed/required key set."""
    args = {}
    for token in tokens:
        if "=" not in token:
            return None, SYNTAX
        key, _, raw = token.partition("=")
        key = key.lower()
        if not key or raw == "":
            return None, BAD_ARG
        if key in args:
            return None, SYNTAX
        if key not in allowed:
            return None, BAD_ARG
        args[key] = raw
    for key in required:
        if key not in args:
            return None, BAD_ARG
    return args, None
