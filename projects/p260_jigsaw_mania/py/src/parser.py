"""Line tokenizer and validation helpers for the Jigsaw Mania engine."""

ROTATIONS = (0, 90, 180, 270)
DELTAS = (-270, -180, -90, 90, 180, 270)


def tokenize(line):
    """Split a raw stdin line into uppercase command and raw argument list."""
    if line is None:
        return None, []
    text = line.strip()
    if text == "":
        return None, []
    parts = text.split()
    cmd = parts[0].upper()
    return cmd, parts[1:]


def is_int(text):
    """True when the token is a plain optionally signed decimal integer."""
    if text is None or text == "":
        return False
    body = text
    if body[0] in "+-":
        body = body[1:]
    if body == "":
        return False
    for ch in body:
        if ch < "0" or ch > "9":
            return False
    return True


def to_int(text, default=None):
    """Parse a signed integer token; returns default when malformed."""
    if not is_int(text):
        return default
    sign = 1
    body = text
    if body[0] == "-":
        sign = -1
        body = body[1:]
    elif body[0] == "+":
        body = body[1:]
    value = 0
    idx = 0
    while idx < len(body):
        value = value * 10 + (ord(body[idx]) - 48)
        idx += 1
    return sign * value


def parse_positive(token):
    """Parse a token that must be a strictly positive integer, else None."""
    value = to_int(token, None)
    if value is None:
        return None
    if value <= 0:
        return None
    return value


def parse_nonneg(token):
    """Parse a token that must be a non-negative integer, else None."""
    value = to_int(token, None)
    if value is None:
        return None
    if value < 0:
        return None
    return value


def parse_rotation(token):
    """Parse a rotation token; normalizes negatives modulo 360."""
    value = to_int(token, None)
    if value is None:
        return None
    norm = value % 360
    for allowed in ROTATIONS:
        if norm == allowed:
            return norm
    return None


def parse_delta(token):
    """Parse a rotation delta token restricted to the legal delta set."""
    value = to_int(token, None)
    if value is None:
        return None
    for allowed in DELTAS:
        if value == allowed:
            return value
    return None


def expect_count(args, count):
    """Validation guard: exactly `count` argument tokens present."""
    if args is None:
        return False
    if len(args) != count:
        return False
    return True


def clamp_index(value, limit):
    """Return the value when inside [0, limit), otherwise -1."""
    if value is None:
        return -1
    if value < 0:
        return -1
    if value >= limit:
        return -1
    return value
