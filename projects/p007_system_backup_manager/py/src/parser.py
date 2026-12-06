"""Line tokenizing, strict integer parsing and identifier helpers."""

ERR_ARGS = "ERR ARGS"
ERR_RANGE = "ERR RANGE"
ERR_DUP = "ERR DUP"
ERR_NOTFOUND = "ERR NOTFOUND"
ERR_KIND = "ERR KIND"
ERR_STATE = "ERR STATE"
ERR_SNAP = "ERR SNAP"
ERR_CMD = "ERR CMD"

MAX_NAME = 24
MAX_SIZE = 1000000000
MAX_ITEMS = 2000000000
MIN_LIMIT = 1
MAX_LIMIT = 50


def split_tokens(line):
    """Whitespace tokenizer; returns an empty list for blank input."""
    return line.split()


def command_of(tokens):
    if not tokens:
        return ""
    return tokens[0].upper()


def valid_int(text):
    """Strict non-negative decimal integer parse; None on garbage."""
    if not text:
        return None
    body = text
    if body[0] == "+":
        body = body[1:]
    if not body:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    return int(body)


def numeric_id(token, prefix):
    """Parse 'V12' / 'S3' into 12 / 3; None when malformed."""
    if token is None or len(token) < 2:
        return None
    if token[0].upper() != prefix:
        return None
    return valid_int(token[1:])


def clamp_limit(limit):
    """LIST cap: reject below one, clamp oversized limits to fifty."""
    if limit is None:
        return None
    if limit < MIN_LIMIT:
        return None
    if limit > MAX_LIMIT:
        return MAX_LIMIT
    return limit


def valid_name(name):
    if not name or len(name) > MAX_NAME:
        return False
    return True


def in_size_range(size):
    if size is None:
        return False
    if size < 0 or size > MAX_SIZE:
        return False
    return True
