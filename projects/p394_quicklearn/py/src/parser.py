"""Tokenizing and strict integer/identifier validation for QuickLearn."""

MAX_TOKEN_LEN = 9
ID_MAX = 24


def tokenize(line):
    """Split a raw input line on whitespace, dropping empty tokens."""
    return line.split()


def _is_digit(ch):
    return "0" <= ch <= "9"


def _is_alpha(ch):
    return ("a" <= ch <= "z") or ("A" <= ch <= "Z")


def parse_int(tok):
    """Parse a signed decimal integer, returning None on any malformation."""
    if tok is None or len(tok) == 0 or len(tok) > MAX_TOKEN_LEN:
        return None
    i = 1 if tok[0] in "+-" else 0
    if i >= len(tok):
        return None
    while i < len(tok):
        if not _is_digit(tok[i]):
            return None
        i += 1
    return int(tok)


def parse_range(tok, lo, hi):
    """Parse an integer constrained to the inclusive range [lo, hi]."""
    value = parse_int(tok)
    if value is None:
        return None
    if value < lo or value > hi:
        return None
    return value


def parse_id(tok):
    """Validate a card identifier: ASCII alphanumeric, '_' or '-'."""
    if tok is None or len(tok) == 0 or len(tok) > ID_MAX:
        return None
    for ch in tok:
        if _is_alpha(ch) or _is_digit(ch) or ch == "_" or ch == "-":
            continue
        return None
    return tok


def parse_category(tok):
    """Validate a category name: ASCII alphanumeric or underscore."""
    if tok is None or len(tok) == 0 or len(tok) > ID_MAX:
        return None
    for ch in tok:
        if _is_alpha(ch) or _is_digit(ch) or ch == "_":
            continue
        return None
    return tok


def join_title(tokens, start):
    """Join the tail tokens into the single-space title string."""
    if start >= len(tokens):
        return ""
    return " ".join(tokens[start:]).strip()


def is_star(tok):
    return tok == "*"
