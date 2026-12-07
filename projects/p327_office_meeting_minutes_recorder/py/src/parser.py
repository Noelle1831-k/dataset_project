"""Token and scalar validation helpers for the minutes protocol."""


def tokenize(line):
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def parse_int(token):
    if not token:
        return None
    start = 0
    if token[0] in "+-":
        start = 1
    if start == len(token):
        return None
    for ch in token[start:]:
        if ch < "0" or ch > "9":
            return None
    return int(token)


def check_range(value, low, high):
    if value is None:
        return "NUM"
    if value < low or value > high:
        return "RANGE"
    return None


def valid_id(token):
    if not token or len(token) > 31:
        return False
    for ch in token:
        if not (ch.isalnum() or ch in "_-"):
            return False
    return True


def valid_word(token):
    if not token or len(token) > 31:
        return False
    for ch in token:
        if not (ch.isalnum() or ch in "_-."):
            return False
    return True


def valid_title(token):
    if not token or len(token) > 64:
        return False
    for ch in token:
        if ord(ch) < 33 or ord(ch) > 126:
            return False
    return True


def parse_scope(token):
    if token in ("OPEN", "CLOSED", "ALL"):
        return token
    return None
