"""Line tokenizer, strict integer parsing and name validators."""

UNIT_NAMES = ("infantry", "archer", "cavalry", "siege")
BUILD_NAMES = ("farm", "barracks", "market", "quarry", "wall")
INT_LIMIT = 2000000000


def tokenize(line):
    """Split a protocol line on arbitrary whitespace."""
    return line.split()


def parse_int(text):
    """Strict signed base-10 integer parser; None on any syntax error."""
    if not text:
        return None
    index = 0
    sign = 1
    if text[0] == "-":
        sign = -1
        index = 1
    elif text[0] == "+":
        index = 1
    if index >= len(text):
        return None
    value = 0
    while index < len(text):
        ch = text[index]
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > INT_LIMIT:
            return None
        index += 1
    return sign * value


def parse_bounded(text, low, high):
    """Parse an integer and enforce an inclusive range."""
    value = parse_int(text)
    if value is None or value < low or value > high:
        return None
    return value


def unit_index(name):
    """Map a unit name to its index, or -1 when unknown."""
    for index in range(len(UNIT_NAMES)):
        if UNIT_NAMES[index] == name:
            return index
    return -1


def building_index(name):
    """Map a building name to its index, or -1 when unknown."""
    for index in range(len(BUILD_NAMES)):
        if BUILD_NAMES[index] == name:
            return index
    return -1


def command_of(tokens):
    """Return the uppercase command token or None for an empty line."""
    if not tokens:
        return None
    return tokens[0]


def is_quit(tokens):
    """Detect the explicit quit token."""
    return len(tokens) == 1 and tokens[0] == "QUIT"
