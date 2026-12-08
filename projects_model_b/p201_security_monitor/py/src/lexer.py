"""Line tokenizer plus typed numeric and syntax validators."""

PROTOCOLS = ("icmp", "tcp", "udp")
ID_MAX = 16
BYTES_MAX = 1000000000
PORT_MIN = 1
PORT_MAX = 65535
DIGITS = "0123456789"
ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"


class LexError(Exception):
    """Decoding failure carrying a stable ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_tokens(line):
    """Split a raw input line into whitespace-separated tokens."""
    return line.strip().split()


def parse_pairs(tokens):
    """Decode `key=value` tokens into a dict, rejecting duplicates."""
    pairs = {}
    for token in tokens:
        if token.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = token.split("=")
        key = key.strip().lower()
        if not key or not value:
            raise LexError("SYNTAX")
        if key in pairs:
            raise LexError("BAD_ARG")
        pairs[key] = value
    return pairs


def require_keys(pairs, required, optional=()):
    """Enforce an exact key set for one command."""
    allowed = set(required) | set(optional)
    for key in pairs:
        if key not in allowed:
            raise LexError("BAD_ARG")
    for key in required:
        if key not in pairs:
            raise LexError("SYNTAX")


def parse_int(value, low, high):
    """Parse an unsigned decimal in [low, high] using ASCII digits only."""
    if not value or value[0] in "+-":
        raise LexError("BAD_ARG")
    for ch in value:
        if ch not in DIGITS:
            raise LexError("BAD_ARG")
    number = int(value)
    if number < low or number > high:
        raise LexError("BAD_ARG")
    return number


def validate_id(value):
    """Validate a flow identifier."""
    if not value or len(value) > ID_MAX:
        raise LexError("BAD_ARG")
    for ch in value:
        if ch not in ID_CHARS:
            raise LexError("BAD_ARG")
    return value


def validate_ip(value):
    """Validate dotted-quad IPv4 text and return it unchanged."""
    parts = value.split(".")
    if len(parts) != 4:
        raise LexError("BAD_ARG")
    for part in parts:
        if not part or len(part) > 3:
            raise LexError("BAD_ARG")
        for ch in part:
            if ch not in DIGITS:
                raise LexError("BAD_ARG")
        if int(part) > 255:
            raise LexError("BAD_ARG")
    return value


def validate_proto(value):
    """Normalise and validate a transport protocol token."""
    proto = value.lower()
    if proto not in PROTOCOLS:
        raise LexError("BAD_ARG")
    return proto


def validate_port(value):
    return parse_int(value, PORT_MIN, PORT_MAX)


def validate_bytes(value):
    return parse_int(value, 0, BYTES_MAX)
