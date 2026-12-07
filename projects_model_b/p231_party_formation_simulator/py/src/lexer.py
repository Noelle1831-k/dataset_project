"""Token decoding and syntax validation for the command stream."""

MIN_STAT = 0
MAX_STAT = 10000
MAX_ID_LEN = 24


class LexError(Exception):
    """Raised when a command token violates the line grammar."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def is_identifier(value):
    """Return True for a compact ASCII identifier."""
    if not value or len(value) > MAX_ID_LEN:
        return False
    return all((c.isascii() and c.isalnum()) or c in "-_" for c in value)


def require_id(value):
    """Validate and return an identifier."""
    if not is_identifier(value):
        raise LexError("ERR ARG")
    return value


def decode_int(raw, low=MIN_STAT, high=MAX_STAT):
    """Decode an exact base-ten integer inside inclusive bounds."""
    text = raw
    if text.startswith("-"):
        text = text[1:]
    if not text or not text.isascii() or not text.isdigit():
        raise LexError("ERR ARG")
    value = int(raw)
    if value < low or value > high:
        raise LexError("ERR BOUNDS")
    return value


def decode_list(raw, low_count, high_count):
    """Split a comma list and validate each identifier plus list length."""
    parts = raw.split(",")
    if any(not is_identifier(part) for part in parts):
        raise LexError("ERR ARG")
    if len(parts) < low_count or len(parts) > high_count:
        raise LexError("ERR PARTY_SIZE")
    if len(set(parts)) != len(parts):
        raise LexError("ERR MEMBER_DUP")
    return parts


def parse_line(line):
    """Parse a command line into an uppercase verb and key/value map."""
    tokens = line.split()
    if not tokens:
        return None
    command = tokens[0].upper()
    args = {}
    for token in tokens[1:]:
        if token.count("=") != 1:
            raise LexError("ERR SYNTAX")
        key, value = token.split("=", 1)
        if not key or not value or key in args:
            raise LexError("ERR SYNTAX")
        args[key] = value
    return command, args
