class ProtocolError(Exception):
    """Protocol-level failure carrying a stable error code."""
    def __init__(self, code):
        self.code = code


ARITY = {
    "CREATE": 4, "BRUSH": 6, "NOISE": 4, "BLEND": 4,
    "ROLLBACK": 2, "REPORT": 1, "LEADERBOARD": 2,
}


def tokenize(line):
    """Split a command line and reject unknown commands or bad arity."""
    parts = line.split()
    if not parts:
        return None
    cmd = parts[0].upper()
    if cmd in ("EXIT", "QUIT"):
        return cmd, []
    if cmd not in ARITY:
        raise ProtocolError("UNKNOWN")
    if len(parts) - 1 != ARITY[cmd]:
        raise ProtocolError("SYNTAX")
    return cmd, parts[1:]


def valid_id(text):
    """Accept short lowercase/uppercase ASCII identifiers."""
    if not 1 <= len(text) <= 8:
        return False
    for ch in text:
        if not (ch.isascii() and (ch.isalnum() or ch == "_")):
            return False
    return True


def to_int(text, low, high):
    """Decode a bounded decimal integer, reporting ERR ARG on failure."""
    try:
        value = int(text, 10)
    except (TypeError, ValueError):
        raise ProtocolError("ARG")
    if value < low or value > high:
        raise ProtocolError("ARG")
    return value


def decode_id(text):
    """Validate and return a texture identifier."""
    if not valid_id(text):
        raise ProtocolError("ARG")
    return text
