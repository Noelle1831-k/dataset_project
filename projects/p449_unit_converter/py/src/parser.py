"""Line tokenizer and strict integer/identifier validation helpers."""

DIMS = ["length", "mass", "volume", "temp", "time"]
NAME_MAX = 24
FACTOR_MIN = 1
FACTOR_MAX = 1000000
OFFSET_ABS = 1000000
BATCH_MAX = 12
VALUE_MAX = 100000000


def split_line(line):
    text = line.strip()
    if text == "":
        return []
    return text.split()


def parse_int(tok):
    """Strict signed 64-bit-ish decimal parse; returns None when invalid."""
    if tok is None or tok == "":
        return None
    body = tok
    sign = 1
    if body[0] == "+":
        body = body[1:]
    elif body[0] == "-":
        sign = -1
        body = body[1:]
    if body == "":
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    if len(body) > 12:
        return None
    mag = 0
    for ch in body:
        mag = mag * 10 + (ord(ch) - 48)
    return sign * mag


def parse_name(tok):
    if tok is None:
        return None
    if len(tok) < 1 or len(tok) > NAME_MAX:
        return None
    first = tok[0]
    if first < "a" or first > "z":
        return None
    for ch in tok[1:]:
        if not (("a" <= ch <= "z") or ("0" <= ch <= "9") or ch == "_"):
            return None
    return tok


def parse_dim(tok):
    if tok in DIMS:
        return tok
    return None


def in_range(value, low, high):
    if value is None:
        return False
    return low <= value <= high


def clamp_count(count, limit):
    if count < 0:
        return 0
    if count > limit:
        return limit
    return count
