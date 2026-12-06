"""Token scanning and strict integer / domain validation helpers."""

MAX_TOKEN = 40


def tokenize(line):
    """Split a raw input line into whitespace separated tokens."""
    return line.strip().split()


def parse_int(tok):
    """Parse a strictly signed decimal integer, returning None on failure."""
    if not tok:
        return None
    digits = tok
    if digits[0] in "+-":
        digits = digits[1:]
    if not digits or len(digits) > 10:
        return None
    for ch in digits:
        if ch < "0" or ch > "9":
            return None
    value = int(tok)
    if value > 1000000000 or value < -1000000000:
        return None
    return value


def parse_range(tok, lo, hi):
    """Parse an integer constrained to the inclusive range [lo, hi]."""
    value = parse_int(tok)
    if value is None:
        return None
    if value < lo or value > hi:
        return None
    return value


def is_symptom(tok):
    """A symptom token is 1..32 chars from [a-z0-9_]."""
    if not tok or len(tok) > 32:
        return False
    if tok[0] < "a" or tok[0] > "z":
        return False
    for ch in tok:
        ok = ("a" <= ch <= "z") or ("0" <= ch <= "9") or ch == "_"
        if not ok:
            return False
    return True


def is_selector(tok):
    """LIST/TREND selectors accept either '*' or a valid symptom token."""
    if tok == "*":
        return True
    return is_symptom(tok)


def starts_with(text, prefix):
    """Prefix test used by the listing predicate."""
    if len(prefix) > len(text):
        return False
    index = 0
    while index < len(prefix):
        if text[index] != prefix[index]:
            return False
        index += 1
    return True
