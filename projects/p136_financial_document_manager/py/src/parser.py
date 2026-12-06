TODAY = 20260101
DOC_TYPES = ("INVOICE", "RECEIPT", "PAYMENT", "TAX")
MAX_AMOUNT = 1000000000
MAX_ID_LEN = 12
MAX_TAG_LEN = 16


def tokenize(line):
    return line.strip().split()


def parse_int(tok):
    if tok is None or tok == "":
        return None
    if tok[0] == "-":
        sign = -1
        start = 1
    else:
        sign = 1
        start = 0
    if start >= len(tok) or len(tok) - start > 10:
        return None
    value = 0
    for ch in tok[start:]:
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
    value *= sign
    if value < -2147483648 or value > 2147483647:
        return None
    return value


def valid_id(tok):
    if tok is None or len(tok) < 1 or len(tok) > MAX_ID_LEN:
        return False
    for ch in tok:
        if ch.isalpha() or ch.isdigit() or ch == "_":
            continue
        return False
    return True


def valid_tag(tok):
    if tok is None or len(tok) < 1 or len(tok) > MAX_TAG_LEN:
        return False
    for ch in tok:
        if ch.isalpha() or ch.isdigit() or ch == "_":
            continue
        return False
    return True


def is_leap(year):
    return (year % 4 == 0 and year % 100 != 0) or year % 400 == 0


def valid_date(tok):
    value = parse_int(tok)
    if value is None or value < 20000101 or value > 21001231:
        return False
    if len(tok) != 8:
        return False
    year = value // 10000
    month = (value // 100) % 100
    day = value % 100
    if month < 1 or month > 12:
        return False
    days = (31, 29 if is_leap(year) else 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31)
    return day >= 1 and day <= days[month - 1]


def parse_type(tok):
    for name in DOC_TYPES:
        if tok == name:
            return name
    return None


def parse_type_or_all(tok):
    if tok == "ALL":
        return "ALL"
    return parse_type(tok)


def valid_amount(tok):
    value = parse_int(tok)
    if value is None or value < 0 or value > MAX_AMOUNT:
        return None
    return value


def valid_k(tok):
    value = parse_int(tok)
    if value is None or value < 1 or value > 1000:
        return None
    return value
