"""Token validation and exact decimal integer parsing."""

MAX_CASH = 1000000000000
MAX_PRICE = 1000000000
MAX_STOCK = 10000
MAX_DAYS = 365
MAX_HISTORY = 1000


def split_line(line):
    text = line.strip()
    if not text:
        return []
    return text.split()


def is_word(text):
    if text is None or len(text) == 0 or len(text) > 32:
        return False
    for ch in text:
        upper = ch >= "A" and ch <= "Z"
        lower = ch >= "a" and ch <= "z"
        digit = ch >= "0" and ch <= "9"
        if not (upper or lower or digit or ch == "_" or ch == "-"):
            return False
    return True


def parse_int(token, low, high):
    if token is None or len(token) == 0:
        return 0, "ERR_INT"
    start = 0
    sign = 1
    if token[0] == "+" or token[0] == "-":
        sign = -1 if token[0] == "-" else 1
        start = 1
    if start == len(token):
        return 0, "ERR_INT"
    digits = token[start:]
    if len(digits) > 15:
        return 0, "ERR_RANGE"
    value = 0
    for ch in digits:
        if ch < "0" or ch > "9":
            return 0, "ERR_INT"
        value = value * 10 + int(ch)
    value *= sign
    if value < low or value > high:
        return 0, "ERR_RANGE"
    return value, ""


def as_error(code):
    if code.startswith("ERR "):
        return code
    if code.startswith("ERR_"):
        return "ERR " + code[4:]
    return code
