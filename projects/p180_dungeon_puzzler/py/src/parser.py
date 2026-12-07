"""Line tokenizer and strict integer argument parsing helpers."""

KINDS = ("LOGIC", "RIDDLE", "TRAP", "MAZE")


def tokens(line):
    """Split a command line into whitespace separated tokens."""
    return [part for part in line.strip().split() if part]


def to_int(text):
    """Parse an optionally signed decimal integer without exceptions."""
    if text is None or text == "":
        return False, 0
    body = text[1:] if text[0] in "+-" else text
    if body == "" or not body.isdigit():
        return False, 0
    value = int(body)
    return True, -value if text[0] == "-" else value


def to_int_range(text, low, high):
    """Parse an integer and enforce an inclusive range."""
    ok, value = to_int(text)
    if not ok or value < low or value > high:
        return False, 0
    return True, value


def is_kind(text):
    """Check whether a token is one of the supported puzzle kinds."""
    for kind in KINDS:
        if text == kind:
            return True
    return False


def kind_index(text):
    """Return the index of a kind token, or -1 when unknown."""
    index = 0
    while index < len(KINDS):
        if KINDS[index] == text:
            return index
        index += 1
    return -1


def parse_room(text, rooms):
    """Parse a 1-based room number bounded by the dungeon size."""
    return to_int_range(text, 1, rooms)


def arity(tok, expected):
    """Check that a token list has exactly the expected length."""
    return len(tok) == expected
