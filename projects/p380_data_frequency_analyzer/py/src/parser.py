MAX_NAME = 24
MAX_CAP = 5000
MAX_VALUE = 1000000
MIN_VALUE = -1000000
MAX_INT = 100000000


def split_ws(line):
    return line.split()


def parse_int(tok):
    if tok is None or tok == "":
        return None
    start = 1 if tok[0] in "+-" else 0
    if start >= len(tok) or len(tok) - start > 9:
        return None
    value = 0
    i = start
    while i < len(tok):
        ch = tok[i]
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        i += 1
    if start == 1 and tok[0] == "-":
        value = -value
    return value


def valid_name(name):
    if name is None or len(name) == 0 or len(name) > MAX_NAME:
        return False
    first = name[0]
    if not (("a" <= first <= "z") or ("A" <= first <= "Z")):
        return False
    i = 1
    while i < len(name):
        ch = name[i]
        ok = ("a" <= ch <= "z") or ("A" <= ch <= "Z")
        ok = ok or ("0" <= ch <= "9") or ch == "_"
        if not ok:
            return False
        i += 1
    return True


def parse_cap(tok):
    value = parse_int(tok)
    if value is None or value < 1 or value > MAX_CAP:
        return None
    return value


def parse_value(tok):
    value = parse_int(tok)
    if value is None or value < MIN_VALUE or value > MAX_VALUE:
        return None
    return value


def parse_positive(tok):
    value = parse_int(tok)
    if value is None or value <= 0:
        return None
    return value
