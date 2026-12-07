"""Lexical helpers for the Data Summarizer protocol."""

MAX_IDENT = 24
MAX_VALUE = 1000000000
MIN_VALUE = -1000000000


def tokenize(line):
    """Split one protocol line into whitespace separated tokens."""
    return line.strip().split()


def is_alpha_char(ch):
    return ("A" <= ch <= "Z") or ("a" <= ch <= "z")


def is_digit_char(ch):
    return "0" <= ch <= "9"


def is_ident(token):
    """Identifiers: ASCII letter or underscore first, then alnum/underscore."""
    if token is None:
        return False
    if len(token) == 0 or len(token) > MAX_IDENT:
        return False
    head = token[0]
    if not (is_alpha_char(head) or head == "_"):
        return False
    index = 1
    while index < len(token):
        ch = token[index]
        if not (is_alpha_char(ch) or is_digit_char(ch) or ch == "_"):
            return False
        index += 1
    return True


def parse_int(token):
    """Signed base-10 integer parser with an explicit magnitude guard."""
    if token is None or len(token) == 0:
        return None
    text = token
    negative = False
    start = 0
    if text[0] == "-":
        negative = True
        start = 1
    if start >= len(text):
        return None
    digits = 0
    index = start
    while index < len(text):
        if not is_digit_char(text[index]):
            return None
        digits += 1
        index += 1
    if digits == 0 or digits > 11:
        return None
    value = int(text)
    if value < MIN_VALUE or value > MAX_VALUE:
        return None
    return value


def parse_uint(token):
    """Non-negative integer parser used for ids, counts and top-k."""
    value = parse_int(token)
    if value is None or value < 0:
        return None
    return value


def command_of(tokens):
    """Uppercase command word, or an empty string for blank input."""
    if len(tokens) == 0:
        return ""
    return tokens[0].upper()


def token_at(tokens, index):
    """Safe positional read that never raises for short argv lists."""
    if index < 0 or index >= len(tokens):
        return None
    return tokens[index]
