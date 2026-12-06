"""Token and scalar parsers shared by the financial planner commands."""

MAX_AMOUNT = 10 ** 12
MAX_ID = 10 ** 9
MAX_DAY = 31
MAX_CATEGORY = 15


def tokenize(line):
    return line.strip().split()


def parse_int(token, low, high):
    if not token:
        return None
    if token[0] == "-":
        return None
    for ch in token:
        if ch < "0" or ch > "9":
            return None
    if len(token) > 1 and token[0] == "0":
        return None
    value = int(token)
    if value < low or value > high:
        return None
    return value


def valid_category(token):
    if len(token) == 0 or len(token) > MAX_CATEGORY:
        return False
    for ch in token:
        if not (ch.isalnum() or ch == "_"):
            return False
    return True


def valid_kind(token):
    return token == "IN" or token == "EX"
