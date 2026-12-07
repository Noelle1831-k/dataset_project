"""Strict tokenizer and integer parsing helpers for the Sudoku CLI."""

INT_MAX = 2147483647


def parse_int(token):
    """Parse a strictly signed base-10 integer, returning None on overflow or junk."""
    if token is None:
        return None
    text = token.strip()
    if not text:
        return None
    sign = 1
    start = 0
    if text[0] == "-":
        sign = -1
        start = 1
    elif text[0] == "+":
        start = 1
    if start >= len(text):
        return None
    value = 0
    for ch in text[start:]:
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > INT_MAX:
            return None
    return sign * value


def parse_bounded(token, low, high):
    """Return a bounded integer or None when the token is malformed/out of range."""
    value = parse_int(token)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def parse_coord(token):
    """Coordinates in this engine are one-based and range from 1 to 9."""
    return parse_bounded(token, 1, 9)


def parse_symbol(token):
    """Symbols are represented by the integers 1 through 9."""
    return parse_bounded(token, 1, 9)


def tokenize(line):
    """Split a physical input line into whitespace-delimited tokens."""
    return line.strip().split()


def command_name(tokens):
    """Extract the case-insensitive command word from a token list."""
    if not tokens:
        return ""
    return tokens[0].upper()


def exact_args(tokens, count):
    """Check for exactly count arguments after the command word."""
    return len(tokens) == count + 1
