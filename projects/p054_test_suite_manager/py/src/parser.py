"""Line tokenizer plus identifier and integer validation helpers."""

MAX_ID_LEN = 24
INT_LIMIT = 2147483647


def split_line(line):
    """Trim a raw stdin line and split it into whitespace separated tokens."""
    stripped = line.strip()
    if not stripped:
        return []
    parts = stripped.split()
    return [piece for piece in parts if piece]


def parse_uint(token):
    """Strict unsigned decimal: digits only, no sign, no redundant leading zero."""
    if token is None or token == "":
        return None
    for ch in token:
        if ch < "0" or ch > "9":
            return None
    if len(token) > 1 and token[0] == "0":
        return None
    if len(token) > 12:
        return None
    value = int(token)
    if value < 0 or value > INT_LIMIT:
        return None
    return value


def parse_int(token):
    """Signed decimal used by probes; the sign is applied explicitly."""
    if token is None or token == "":
        return None
    sign = 1
    body = token
    if body[0] == "-" or body[0] == "+":
        if body[0] == "-":
            sign = -1
        body = body[1:]
        if body == "":
            return None
    base = parse_uint(body)
    if base is None:
        return None
    return sign * base


def valid_id(token):
    if token is None or len(token) == 0 or len(token) > MAX_ID_LEN:
        return False
    for ch in token:
        if not (ch.isalnum() or ch == "_" or ch == "-"):
            return False
    return True


def parse_range(token, low, high):
    """Parse an unsigned integer and accept it only inside [low, high]."""
    value = parse_uint(token)
    if value is None:
        return None
    if value < low:
        return None
    if value > high:
        return None
    return value


def command_name(token):
    """Normalize the verb so that commands are case insensitive."""
    if token is None:
        return ""
    return token.upper()
