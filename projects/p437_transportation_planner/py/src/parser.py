"""Tokenizer and strict scalar parsers shared by every command handler."""

MODES = ("BUS", "TRAIN", "CAR", "WALK")


def is_space(ch):
    return ch == " " or ch == "\t" or ch == "\r" or ch == "\n" or ch == "\f" or ch == "\v"


def split_line(line):
    tokens = []
    current = ""
    for ch in line:
        if is_space(ch):
            if current != "":
                tokens.append(current)
                current = ""
        else:
            current += ch
    if current != "":
        tokens.append(current)
    return tokens


def is_ascii_alnum(ch):
    code = ord(ch)
    if 48 <= code <= 57:
        return True
    if 65 <= code <= 90:
        return True
    if 97 <= code <= 122:
        return True
    return False


def is_code(token):
    if not token or len(token) > 12:
        return False
    for ch in token:
        if not is_ascii_alnum(ch):
            return False
    return True


def is_ident(token):
    if not token or len(token) > 16:
        return False
    for ch in token:
        if not is_ascii_alnum(ch) and ch != "_":
            return False
    return True


def parse_int(token):
    """Return (value, ok). Accepts an optional leading '+' or '-' sign."""
    if not token or len(token) > 12:
        return (0, False)
    sign = 1
    start = 0
    if token[0] == "-":
        sign = -1
        start = 1
    elif token[0] == "+":
        start = 1
    if start >= len(token):
        return (0, False)
    total = 0
    for pos in range(start, len(token)):
        code = ord(token[pos])
        if code < 48 or code > 57:
            return (0, False)
        total = total * 10 + (code - 48)
        if total > 1000000000:
            return (0, False)
    return (sign * total, True)


def parse_bounded(token, low, high):
    """Return (value, 0) on success, (0, 1) on bad syntax, (0, 2) on range."""
    value, ok = parse_int(token)
    if not ok:
        return (0, 1)
    if value < low or value > high:
        return (0, 2)
    return (value, 0)


def parse_mode(token):
    upper = token.upper()
    for mode in MODES:
        if mode == upper:
            return mode
    return None
