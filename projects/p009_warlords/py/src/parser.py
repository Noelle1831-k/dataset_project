"""Token and scalar parsing shared by the Warlords command engine."""

TERRAINS = ("plains", "hills", "forest", "capital")
MAX_ID = 1000000
MAX_AMOUNT = 1000000
MAX_TOKEN = 32


def tokenize(line):
    """Split one input line into whitespace-delimited command tokens."""
    return line.strip().split()


def is_ident(text):
    """Accept a short non-empty ASCII word made of letters, digits or '_'."""
    if text is None or len(text) < 1 or len(text) > MAX_TOKEN:
        return False
    for ch in text:
        code = ord(ch)
        if not (48 <= code <= 57 or 65 <= code <= 90 or 97 <= code <= 122 or code == 95):
            return False
    return True


def parse_int(text, low, high):
    """Parse a bounded decimal integer without relying on host exceptions."""
    if text is None or len(text) == 0:
        return None
    start = 0
    sign = 1
    if text[0] == "-":
        sign = -1
        start = 1
    elif text[0] == "+":
        start = 1
    if start == len(text):
        return None
    value = 0
    for pos in range(start, len(text)):
        code = ord(text[pos])
        if code < 48 or code > 57:
            return None
        value = value * 10 + (code - 48)
        if value > MAX_AMOUNT + 1:
            return None
    value = sign * value
    if value < low or value > high:
        return None
    return value


def is_terrain(text):
    """Return True when text names a supported battlefield terrain."""
    return text in TERRAINS


def parse_positive(text):
    """Parse a positive province id in the legal id range."""
    return parse_int(text, 1, MAX_ID)


def parse_amount(text):
    """Parse a non-negative resource amount."""
    return parse_int(text, 0, MAX_AMOUNT)
