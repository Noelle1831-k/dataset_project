"""Token decoding and syntax validation for the ThreatInspector protocol."""

MAX_TOKENS = 14
MAX_NUMBER = 1000000


class LexError(Exception):
    """Carries a stable protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def decode_int(raw):
    """Parse an optional-sign decimal integer without float conversion."""
    body = raw[1:] if raw.startswith("-") else raw
    if not body or len(body) > 8 or not body.isdigit():
        raise LexError("SYNTAX")
    value = int(raw)
    if abs(value) > MAX_NUMBER:
        raise LexError("SCORE")
    return value


def parse_line(line):
    """Return (command, args) or None for a blank line."""
    text = line.strip()
    if not text:
        return None
    parts = text.split()
    if len(parts) > MAX_TOKENS:
        raise LexError("SYNTAX")
    command = parts[0].upper()
    args = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = token.split("=")
        key = key.lower()
        if not key or not value or key in args:
            raise LexError("SYNTAX")
        args[key] = value
    return command, args


def require_keys(args, allowed, required):
    """Reject unknown keys, then reject missing required keys."""
    for key in args:
        if key not in allowed:
            raise LexError("SYNTAX")
    for key in required:
        if key not in args:
            raise LexError("ARGS")


def optional_int(args, key, default):
    """Decode an integer key or return its default."""
    return decode_int(args[key]) if key in args else default


def enforce_arity(command, args):
    """Commands without arguments must stay bare."""
    if command in ("REPORT", "EXIT", "QUIT") and args:
        raise LexError("SYNTAX")
