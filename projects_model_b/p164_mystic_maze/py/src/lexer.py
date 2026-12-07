"""Line tokenizer and numeric decoders for the Mystic Maze protocol."""

VERBS = frozenset(
    ["REGISTER", "MOVE", "ENGAGE", "UPGRADE", "FILTER", "SCORE", "ROLLBACK", "EXIT", "QUIT"]
)

ID_LIMIT = 24
INT_DIGITS = 9


class CommandError(Exception):
    """Protocol failure carrying a stable error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def require_keys(params, keys):
    """Raise SYNTAX when any required key is absent."""
    for key in keys:
        if key not in params:
            raise CommandError("SYNTAX")


def reject_extra(params, allowed):
    """Raise SYNTAX when an unexpected key is supplied."""
    for key in params:
        if key not in allowed:
            raise CommandError("SYNTAX")


def parse_uint(raw, low, high):
    """Decode an ASCII decimal integer constrained to [low, high]."""
    if not raw or not raw.isascii() or not raw.isdigit():
        raise CommandError("BAD_ARG")
    if len(raw) > INT_DIGITS:
        raise CommandError("RANGE")
    value = int(raw, 10)
    if value < low or value > high:
        raise CommandError("RANGE")
    return value


def parse_id(raw):
    """Validate a hero name: 1..24 ASCII alphanumerics or underscores."""
    if not raw or len(raw) > ID_LIMIT:
        raise CommandError("BAD_ARG")
    for ch in raw:
        if ch == "_":
            continue
        if not ch.isascii() or not ch.isalnum():
            raise CommandError("BAD_ARG")
    return raw


def tokenize(line):
    """Split one command line into (verb, params) or raise SYNTAX."""
    if len(line) > 4096:
        raise CommandError("SYNTAX")
    parts = line.split()
    verb = parts[0].upper()
    params = {}
    for part in parts[1:]:
        if "=" not in part:
            raise CommandError("SYNTAX")
        key, _, raw = part.partition("=")
        key = key.lower()
        if not key or not raw or key in params:
            raise CommandError("SYNTAX")
        params[key] = raw
    return verb, params
