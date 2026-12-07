"""Line tokenization and strict scalar validation helpers."""


def tokenize(line):
    """Split a command line on arbitrary whitespace."""
    return line.split()


def parse_int(token):
    """Parse a strict base-10 signed integer without Python's underscores."""
    if token is None or token == "":
        return None
    index = 0
    sign = 1
    if token[0] == "-" or token[0] == "+":
        if token[0] == "-":
            sign = -1
        index = 1
    if index == len(token):
        return None
    value = 0
    while index < len(token):
        ch = token[index]
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        index += 1
    return sign * value


def in_range(value, low, high):
    """Return whether an integer lies in an inclusive interval."""
    return low <= value <= high


def valid_id(token):
    """Accept compact ASCII identifiers used by dungeon entities."""
    if token is None or len(token) == 0 or len(token) > 16:
        return False
    for ch in token:
        is_lower = "a" <= ch <= "z"
        is_upper = "A" <= ch <= "Z"
        is_digit = "0" <= ch <= "9"
        if not (is_lower or is_upper or is_digit or ch == "_"):
            return False
    return True


def expect_count(tokens, expected):
    """Check the exact token count of a command."""
    return len(tokens) == expected
