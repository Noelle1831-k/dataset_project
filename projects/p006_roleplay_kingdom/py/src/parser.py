"""Line tokenizer plus strict integer and identifier validation helpers."""

MAX_INT = 1000000000
ID_MAX_LEN = 32
KINDS = ("FARM", "MINE", "LUMBER", "QUARRY")


def is_blank(line):
    """A line counts as blank when it holds nothing but whitespace."""
    return line.strip() == ""


def tokenize(line):
    """Split a raw input line into whitespace separated tokens."""
    return line.strip().split()


def parse_int(text, lo, hi):
    """Parse a strict signed decimal integer inside [lo, hi].

    Returns (value, ok). Signs are handled explicitly so that no language
    specific integer parsing quirks can leak into cross-language parity.
    """
    if text is None or text == "":
        return 0, False
    index = 0
    sign = 1
    if text[0] == "-":
        sign = -1
        index = 1
    elif text[0] == "+":
        index = 1
    if index >= len(text):
        return 0, False
    value = 0
    digits = 0
    while index < len(text):
        ch = text[index]
        if ch < "0" or ch > "9":
            return 0, False
        value = value * 10 + (ord(ch) - ord("0"))
        if value > MAX_INT:
            return 0, False
        digits += 1
        index += 1
    if digits == 0:
        return 0, False
    value = value * sign
    if value < lo or value > hi:
        return 0, False
    return value, True


def parse_int_code(text, lo, hi):
    """Parse with an explicit error taxonomy: ERR TYPE vs ERR RANGE."""
    value, ok = parse_int(text, -MAX_INT, MAX_INT)
    if not ok:
        return 0, "ERR TYPE"
    if value < lo or value > hi:
        return 0, "ERR RANGE"
    return value, ""


def valid_id(text):
    """Structure ids are short ASCII alphanumeric/underscore tokens."""
    if text is None or len(text) < 1 or len(text) > ID_MAX_LEN:
        return False
    for ch in text:
        if "a" <= ch <= "z":
            continue
        if "A" <= ch <= "Z":
            continue
        if "0" <= ch <= "9":
            continue
        if ch == "_":
            continue
        return False
    return True


def valid_kind(text):
    """Return True when text names one of the four producer kinds."""
    return text in KINDS


def parse_pair(tokens, offset, lo, hi):
    """Parse two consecutive integer arguments, returning (a, b, ok)."""
    first, ok_a = parse_int(tokens[offset], lo, hi)
    if not ok_a:
        return 0, 0, False
    second, ok_b = parse_int(tokens[offset + 1], lo, hi)
    if not ok_b:
        return 0, 0, False
    return first, second, True
