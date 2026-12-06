INT_MIN = -2147483648
INT_MAX = 2147483647
DIGITS = "0123456789"
NAME_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")
KINDS = ("SECURITY", "RETAIL", "SPORTS")


def tokenize(line):
    return line.split()


def parse_int(tok):
    if tok is None:
        return None
    s = tok
    if s == "":
        return None
    i = 0
    sign = 1
    if s[0] == "-" or s[0] == "+":
        if s[0] == "-":
            sign = -1
        i = 1
    if i >= len(s):
        return None
    value = 0
    while i < len(s):
        ch = s[i]
        if ch not in DIGITS:
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > 2147483648:
            return None
        i += 1
    value *= sign
    if value < INT_MIN or value > INT_MAX:
        return None
    return value


def parse_range(tok, lo, hi):
    value = parse_int(tok)
    if value is None:
        return None
    if value < lo or value > hi:
        return None
    return value


def valid_name(tok):
    if tok is None:
        return False
    n = len(tok)
    if n < 1 or n > 32:
        return False
    for ch in tok:
        if ch not in NAME_CHARS:
            return False
    return True


def parse_kind(tok):
    if tok is None:
        return None
    for kind in KINDS:
        if tok == kind:
            return kind
    return None


def parse_scope(tok):
    if tok is None or tok == "":
        return None
    if tok == "ALL":
        return "ALL"
    if valid_name(tok):
        return tok
    return None


def require_count(tokens, expected):
    if len(tokens) < expected:
        return False
    if len(tokens) > expected:
        return False
    return True


def parse_record(tokens, expected, bounds):
    if len(tokens) != expected:
        return None
    out = []
    i = 1
    while i < expected:
        value = parse_range(tokens[i], bounds[0], bounds[1])
        if value is None:
            return None
        out.append(value)
        i += 1
    return out


def clamp_undo(n, available):
    if n > available:
        return available
    return n
