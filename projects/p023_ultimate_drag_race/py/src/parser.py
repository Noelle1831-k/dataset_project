"""Line tokenizer and primitive integer/id validation helpers."""

MAX_ID_LEN = 15


def split_tokens(line):
    return line.split()


def is_int_token(tok):
    if not tok:
        return False
    start = 0
    if tok[0] == "+" or tok[0] == "-":
        start = 1
    if start >= len(tok):
        return False
    index = start
    while index < len(tok):
        ch = tok[index]
        if ch < "0" or ch > "9":
            return False
        index += 1
    return True


def parse_int(tok):
    if not is_int_token(tok):
        return None
    sign = 1
    if tok[0] == "-":
        sign = -1
    digits = tok[1:] if tok[0] in "+-" else tok
    value = 0
    for ch in digits:
        value = value * 10 + (ord(ch) - ord("0"))
    return sign * value


def parse_range(tok, lo, hi):
    value = parse_int(tok)
    if value is None:
        return None
    if value < lo or value > hi:
        return None
    return value


def is_alpha_num(ch):
    if ch >= "a" and ch <= "z":
        return True
    if ch >= "A" and ch <= "Z":
        return True
    if ch >= "0" and ch <= "9":
        return True
    return False


def is_valid_id(tok):
    if not tok or len(tok) > MAX_ID_LEN:
        return False
    for ch in tok:
        if is_alpha_num(ch):
            continue
        if ch == "_" or ch == "-":
            continue
        return False
    return True
