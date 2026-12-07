"""Tokenization and strict integer/identifier validation."""

MAX_MONEY = 1000000000
MAX_ID_LEN = 24


def tokenize(line):
    return line.strip().split()


def parse_signed_int(text):
    if not text:
        return None
    sign = 1
    start = 0
    if text[0] in "+-":
        if text[0] == "-":
            sign = -1
        start = 1
    if start >= len(text):
        return None
    value = 0
    for ch in text[start:]:
        if "0" <= ch <= "9":
            value = value * 10 + (ord(ch) - 48)
            if value > MAX_MONEY:
                return None
        else:
            return None
    return sign * value


def parse_money(text, minimum):
    value = parse_signed_int(text)
    if value is None or value < minimum or value > MAX_MONEY:
        return None
    return value


def parse_positive_int(text):
    value = parse_signed_int(text)
    if value is None or value <= 0 or value > MAX_MONEY:
        return None
    return value


def valid_id(text):
    if not text or len(text) > MAX_ID_LEN:
        return False
    for ch in text:
        code = ord(ch)
        if not (48 <= code <= 57 or 65 <= code <= 90 or 97 <= code <= 122 or ch in "_-"):
            return False
    return True


def valid_category(text):
    if not text or len(text) > 16:
        return False
    for ch in text:
        if not (("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9") or ch in "_-"):
            return False
    return True


def valid_name(text):
    if not text or len(text) > 32:
        return False
    for ch in text:
        if ord(ch) < 33 or ord(ch) > 126:
            return False
    return True


def parse_command(line):
    tokens = tokenize(line)
    if not tokens:
        return None
    return (tokens[0], tokens[1:])
