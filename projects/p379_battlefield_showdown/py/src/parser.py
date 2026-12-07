"""Line tokenizer and strict integer/identifier validation helpers."""

TEAMS = ("A", "B")


def split_line(line):
    """Split a raw input line into whitespace separated tokens."""
    parts = line.split()
    return parts


def parse_int(text):
    """Return (ok, value) for an optionally signed decimal integer token."""
    if text is None or text == "":
        return (False, 0)
    index = 0
    sign = 1
    if text[0] == "+" or text[0] == "-":
        if len(text) == 1:
            return (False, 0)
        if text[0] == "-":
            sign = -1
        index = 1
    value = 0
    while index < len(text):
        ch = text[index]
        if ch < "0" or ch > "9":
            return (False, 0)
        value = value * 10 + (ord(ch) - 48)
        if value > 1000000000:
            return (False, 0)
        index += 1
    return (True, sign * value)


def parse_ranged(text, low, high):
    """Parse an integer and enforce an inclusive [low, high] domain window."""
    ok, value = parse_int(text)
    if not ok:
        return (False, 0)
    if value < low or value > high:
        return (False, 0)
    return (True, value)


def parse_team(text):
    """Validate a team tag; returns the uppercase tag or None."""
    if text is None:
        return None
    tag = text.upper()
    if tag not in TEAMS:
        return None
    return tag


def valid_id(text):
    """Identifiers are 1..16 chars of letters, digits, underscore or dash."""
    if text is None or len(text) == 0 or len(text) > 16:
        return False
    for ch in text:
        letter = "a" <= ch <= "z" or "A" <= ch <= "Z"
        digit = "0" <= ch <= "9"
        if letter or digit or ch == "_" or ch == "-":
            continue
        return False
    return True


def arity(tokens, expected):
    """Check the token count against the expected command arity."""
    if len(tokens) != expected:
        return False
    return True
