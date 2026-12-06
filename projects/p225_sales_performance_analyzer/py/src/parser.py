"""Tokenizing, integer parsing and lexical validation helpers."""

ID_MIN = 1
ID_MAX = 999999
AMOUNT_MIN = 100
AMOUNT_MAX = 100000000
UNITS_MIN = 1
UNITS_MAX = 1000000
WORD_MIN = 1
WORD_MAX = 16
REGION_MAX = 12
LIMIT_MIN = 1
LIMIT_MAX = 1000


class AppError(Exception):
    def __init__(self, code):
        super().__init__(code)
        self.code = code


def fail(code):
    raise AppError(code)


def tokenize(line):
    text = line.strip()
    if text == "":
        return []
    return text.split()


def _all_digits(body):
    i = 0
    n = len(body)
    while i < n:
        ch = body[i]
        if ch < "0" or ch > "9":
            return False
        i += 1
    return True


def parse_int(token, lo, hi):
    if token is None or token == "":
        fail("ARG")
    body = token
    if body[0] == "+" or body[0] == "-":
        body = body[1:]
    if body == "" or not _all_digits(body):
        fail("ARG")
    value = int(token)
    if value < lo or value > hi:
        fail("RANGE")
    return value


def _ascii_alnum(ch):
    if "a" <= ch <= "z":
        return True
    if "A" <= ch <= "Z":
        return True
    if ch == "_":
        return True
    return "0" <= ch <= "9"


def valid_word(token, max_len):
    if token is None:
        return False
    n = len(token)
    if n < WORD_MIN or n > max_len:
        return False
    for ch in token:
        if not _ascii_alnum(ch):
            return False
    return True


def parse_name(token):
    if not valid_word(token, WORD_MAX):
        fail("ARG")
    return token


def parse_region(token):
    if not valid_word(token, REGION_MAX):
        fail("ARG")
    return token


def parse_id(token):
    return parse_int(token, ID_MIN, ID_MAX)


def parse_amount(token):
    return parse_int(token, AMOUNT_MIN, AMOUNT_MAX)


def parse_units(token):
    return parse_int(token, UNITS_MIN, UNITS_MAX)


def parse_limit(token):
    return parse_int(token, LIMIT_MIN, LIMIT_MAX)


def expect_argc(tokens, expected):
    if len(tokens) != expected:
        fail("SYNTAX")
    return True


def expect_range(tokens, low, high):
    n = len(tokens)
    if n < low or n > high:
        fail("SYNTAX")
    return n
