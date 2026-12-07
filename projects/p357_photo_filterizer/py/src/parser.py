"""Line tokenizer plus integer, identifier and filter-name validation helpers."""

FILTERS = ("bw", "sepia", "vintage", "invert", "artistic")


def tokenize(line):
    return line.strip().split()


def is_int_token(tok):
    if not tok:
        return False
    start = 0
    if tok[0] == "+" or tok[0] == "-":
        start = 1
        if len(tok) == 1:
            return False
    idx = start
    while idx < len(tok):
        ch = tok[idx]
        if ch < "0" or ch > "9":
            return False
        idx += 1
    return True


def parse_int(tok):
    if not is_int_token(tok):
        return None
    return int(tok, 10)


def parse_range(tok, low, high):
    value = parse_int(tok)
    if value is None or value < low or value > high:
        return None
    return value


def valid_id(tok):
    if tok is None or len(tok) < 1 or len(tok) > 16:
        return False
    for ch in tok:
        lower = ch >= "a" and ch <= "z"
        upper = ch >= "A" and ch <= "Z"
        digit = ch >= "0" and ch <= "9"
        if not (lower or upper or digit or ch == "_"):
            return False
    return True


def parse_filter(tok):
    for name in FILTERS:
        if tok == name:
            return name
    return None


def arity(tokens, count):
    return len(tokens) == count
