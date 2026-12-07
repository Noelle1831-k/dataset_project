"""Tokenizer and strict integer/token validation helpers."""

MAX_TOKEN_LEN = 31


def tokenize(line):
    """Split a raw protocol line into whitespace separated tokens."""
    return line.strip().split()


def is_ascii_alnum(ch):
    return ("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9")


def is_name(tok):
    """Return True when tok is a legal identifier-like token."""
    if tok is None:
        return False
    if len(tok) == 0 or len(tok) > MAX_TOKEN_LEN:
        return False
    for ch in tok:
        if not (is_ascii_alnum(ch) or ch == "_" or ch == "-"):
            return False
    return True


def parse_int(tok, low, high):
    """Parse a signed decimal token inside [low, high]; None on any failure."""
    if tok is None or len(tok) == 0 or len(tok) > 12:
        return None
    sign = 1
    body = tok
    if body[0] == "-":
        sign = -1
        body = body[1:]
    elif body[0] == "+":
        body = body[1:]
    if len(body) == 0:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = sign * int(body)
    if value < low or value > high:
        return None
    return value


def command_of(tokens):
    """Uppercase the leading command token, empty string for no tokens."""
    if not tokens:
        return ""
    return tokens[0].upper()


def arity(tokens, expected):
    """Exact token count check including the command token."""
    return len(tokens) == expected


def join_ids(items):
    """Comma join a list of ids, using '-' for the empty selection."""
    if not items:
        return "-"
    return ",".join(items)
