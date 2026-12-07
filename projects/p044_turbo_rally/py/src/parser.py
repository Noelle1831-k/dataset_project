"""Tokenizer and primitive argument parsers for the Turbo Rally CLI."""

SURFACES = ("tarmac", "gravel", "snow")
WEATHERS = ("dry", "wet", "storm")
TIRES = ("soft", "medium", "hard")
STATUS_NAMES = ("ready", "racing", "finished", "retired")

ID_MAX = 16
NAME_MAX = 20
INT_TEXT_MAX = 12


def tokenize(line):
    """Split a raw protocol line into whitespace separated tokens."""
    tokens = []
    for piece in line.strip().split():
        tokens.append(piece)
    return tokens


def parse_int(text):
    """Strict decimal parser; returns (value, ok) and never raises."""
    if text is None:
        return (0, False)
    if len(text) == 0 or len(text) > INT_TEXT_MAX:
        return (0, False)
    index = 0
    sign = 1
    if text[0] == "-":
        sign = -1
        index = 1
    elif text[0] == "+":
        return (0, False)
    if index >= len(text):
        return (0, False)
    value = 0
    while index < len(text):
        ch = text[index]
        if ch < "0" or ch > "9":
            return (0, False)
        value = value * 10 + (ord(ch) - 48)
        index += 1
    return (sign * value, True)


def in_range(value, low, high):
    """Inclusive range guard used by every numeric field."""
    return value >= low and value <= high


def parse_word(text, limit):
    """Validate an identifier made of ASCII letters, digits and underscores."""
    if text is None or len(text) == 0 or len(text) > limit:
        return False
    for ch in text:
        if ch.isalnum() and ch.isascii():
            continue
        if ch == "_":
            continue
        return False
    return True


def lookup(table, word):
    """Map a keyword to its table code, or -1 when unknown."""
    code = 0
    for name in table:
        if name == word:
            return code
        code += 1
    return -1


def parse_count(tokens, least, most):
    """Validate the token count of a command line."""
    n = len(tokens)
    if n < least or n > most:
        return False
    return True


def clamp(value, low, high):
    """Bound a value into the inclusive interval."""
    if value < low:
        return low
    if value > high:
        return high
    return value
