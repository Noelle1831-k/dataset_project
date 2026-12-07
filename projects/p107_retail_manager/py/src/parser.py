"""Line tokenizer plus strict integer and identifier validation helpers."""

MAX_PRICE = 100000
MAX_COST = 100000
MAX_QTY = 5000
MAX_DAYS = 30
MAX_WAGE = 5000
MAX_STAFF = 6
MAX_CASH = 100000000
MAX_CAPACITY = 10000
MAX_RANK = 20


def tokenize(line):
    return line.strip().split()


def parse_int(tok):
    if not tok:
        return None
    sign = 1
    body = tok
    if tok[0] == "-":
        sign = -1
        body = tok[1:]
    elif tok[0] == "+":
        return None
    if not body:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = 0
    for ch in body:
        value = value * 10 + (ord(ch) - 48)
    return sign * value


def in_range(value, low, high):
    if value is None:
        return False
    return value >= low and value <= high


def valid_id(tok):
    if not tok:
        return False
    if len(tok) > 16:
        return False
    first = tok[0]
    if not (("a" <= first <= "z") or ("A" <= first <= "Z") or ("0" <= first <= "9")):
        return False
    for ch in tok:
        if ("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9"):
            continue
        if ch == "_":
            continue
        return False
    return True


def need_args(tokens, count):
    if len(tokens) != count:
        return False
    return True
