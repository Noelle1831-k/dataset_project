"""Line lexer and typed argument decoding for the traffic protocol."""

ALLOWED_ID_CHARS = set("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_.:-")


class ProtocolError(Exception):
    """A recoverable protocol failure carrying a stable error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a line into command and key=value tokens."""
    parts = line.strip().split()
    if not parts:
        raise ProtocolError("EMPTY")
    return parts[0], parts[1:]


def parse_pairs(tokens):
    """Decode tokens into a dictionary, rejecting syntax and duplicates."""
    pairs = {}
    for token in tokens:
        if token.count("=") != 1:
            raise ProtocolError("SYNTAX")
        key, value = token.split("=", 1)
        if not key or not value or key in pairs:
            raise ProtocolError("SYNTAX")
        pairs[key] = value
    return pairs


def parse_int(pairs, key, minimum, maximum, required=False, default=0):
    """Read a bounded decimal integer with an optional default."""
    if key not in pairs:
        if required:
            raise ProtocolError("SYNTAX")
        return default
    text = pairs[key]
    if not text.isdigit():
        raise ProtocolError("BOUNDS")
    value = int(text)
    if value < minimum or value > maximum:
        raise ProtocolError("BOUNDS")
    return value


def parse_id(pairs, key, required=True, default=""):
    """Validate a compact identifier token."""
    if key not in pairs:
        if required:
            raise ProtocolError("SYNTAX")
        return default
    value = pairs[key]
    if not 1 <= len(value) <= 32:
        raise ProtocolError("BOUNDS")
    if any(ch not in ALLOWED_ID_CHARS for ch in value):
        raise ProtocolError("BOUNDS")
    return value


def parse_status(pairs, default=None):
    """Decode an open/closed status into a stable integer mode."""
    if "status" not in pairs:
        return default
    text = pairs["status"]
    if text == "open":
        return 0
    if text == "closed":
        return 1
    raise ProtocolError("BOUNDS")


def reject_extra(pairs, allowed):
    """Fail when an argument is not part of the command grammar."""
    if any(key not in allowed for key in pairs):
        raise ProtocolError("SYNTAX")
