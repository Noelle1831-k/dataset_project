"""Line tokenizer, typed decoders and syntax/bounds validators."""

MIN_DEPTH = 1
MAX_DEPTH = 12
MAX_GOLD = 1000
MAX_POWER = 1000
MAX_THREAT = 100
MAX_REWARD = 100
ID_MAX_LEN = 16
ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"


def split_line(line):
    """Split one raw input line into whitespace-delimited tokens."""
    return line.strip().split()


def command_of(tokens):
    """Return the upper-cased command word, or an empty string."""
    if not tokens:
        return ""
    return tokens[0].upper()


def parse_int(token):
    """Strict base-10 decode; None when the token is not an integer."""
    if token is None or token == "":
        return None
    sign = 1
    body = token
    if body[0] == "-":
        sign = -1
        body = body[1:]
    elif body[0] == "+":
        body = body[1:]
    if body == "":
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    return sign * int(body)


def in_range(value, low, high):
    """Closed-interval bound check that rejects None."""
    if value is None:
        return False
    return low <= value <= high


def valid_id(token):
    """Identifier gate: 1..16 characters from the safe alphabet."""
    if token is None or len(token) < 1 or len(token) > ID_MAX_LEN:
        return False
    for ch in token:
        if ch not in ID_CHARS:
            return False
    return True


def normalize_kind(token):
    """Upper-case an encounter kind token."""
    if not token:
        return ""
    return token.upper()
