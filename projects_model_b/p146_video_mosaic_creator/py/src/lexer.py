"""Line tokenizer and canonical token decoders for the mosaic protocol."""

COMMANDS = (
    "REGISTER",
    "REMOVE",
    "GRID",
    "LAYER",
    "FILTER",
    "RENDER",
    "ROLLBACK",
    "EXIT",
    "QUIT",
)
DIGITS = "0123456789"
LOWER = "abcdefghijklmnopqrstuvwxyz"
ID_MAX_LEN = 16
TAG_MAX_LEN = 8


def tokenize(line):
    """Split one protocol line into whitespace-separated tokens."""
    return line.strip().split()


def is_decimal(token):
    """True when the token is canonical unsigned decimal (no sign, no leading zero)."""
    if token is None or token == "":
        return False
    for ch in token:
        if ch not in DIGITS:
            return False
    if len(token) > 1 and token[0] == "0":
        return False
    return True


def decode_int(token):
    """Decode a canonical integer token, or return None when malformed."""
    if not is_decimal(token):
        return None
    if len(token) > 12:
        return None
    value = 0
    for ch in token:
        value = value * 10 + (ord(ch) - ord("0"))
    return value


def in_range(value, low, high):
    """Bounds predicate shared by every numeric argument."""
    return value is not None and low <= value <= high


def decode_clip_id(token):
    """Validate and return a clip id, or None when the shape is wrong."""
    if token is None or len(token) < 1 or len(token) > ID_MAX_LEN:
        return None
    head = token[0]
    if head not in LOWER:
        return None
    for ch in token[1:]:
        if ch not in LOWER and ch not in DIGITS and ch != "_":
            return None
    return token


def decode_tag(token):
    """Validate and return a lowercase tag, or None when the shape is wrong."""
    if token is None or len(token) < 1 or len(token) > TAG_MAX_LEN:
        return None
    for ch in token:
        if ch not in LOWER:
            return None
    return token


def decode_command(token):
    """Uppercase the command token and report whether the router knows it."""
    if token is None:
        return None, False
    name = token.upper()
    if name not in COMMANDS:
        return name, False
    return name, True
