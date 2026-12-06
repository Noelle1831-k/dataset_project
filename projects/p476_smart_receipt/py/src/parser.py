"""Token scanning and primitive validators for the receipt protocol."""

MAX_ID_LEN = 12
MAX_NAME_LEN = 24
MAX_CAT_LEN = 16


def tokenize(line):
    text = line.strip()
    if not text:
        return []
    return text.split()


def is_alpha_num(ch):
    return ch.isascii() and (ch.isalpha() or ch.isdigit() or ch == "_")


def parse_id(tok):
    if tok is None or not 1 <= len(tok) <= MAX_ID_LEN:
        return None
    for ch in tok:
        if not is_alpha_num(ch):
            return None
    return tok


def parse_name(tok, limit=MAX_NAME_LEN):
    if tok is None or not 1 <= len(tok) <= limit:
        return None
    for ch in tok:
        code = ord(ch)
        if code < 33 or code > 126:
            return None
    return tok


def parse_category(tok, allow_star=False):
    if allow_star and tok == "*":
        return "*"
    return parse_name(tok, MAX_CAT_LEN)


def parse_int(tok, low, high):
    if tok is None or len(tok) == 0:
        return None
    start = 1 if tok[0] == "-" else 0
    if start == len(tok):
        return None
    for ch in tok[start:]:
        if not ch.isdigit():
            return None
    value = int(tok)
    if value < low or value > high:
        return None
    return value


def days_in_month(year, month):
    if month == 2:
        leap = (year % 4 == 0 and year % 100 != 0) or year % 400 == 0
        return 29 if leap else 28
    if month in (4, 6, 9, 11):
        return 30
    return 31


def parse_date(tok):
    if tok is None or len(tok) != 8 or not tok.isdigit():
        return None
    year = int(tok[0:4])
    month = int(tok[4:6])
    day = int(tok[6:8])
    if year < 1970 or year > 2100 or month < 1 or month > 12:
        return None
    if day < 1 or day > days_in_month(year, month):
        return None
    return int(tok)


def parse_amount(tok, allow_zero=False):
    low = 0 if allow_zero else 1
    return parse_int(tok, low, 100000000)


def format_date(value):
    return "%04d%02d%02d" % (value // 10000, (value // 100) % 100, value % 100)
