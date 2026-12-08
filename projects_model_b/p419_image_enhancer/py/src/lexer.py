"""Line tokenization and strict integer/identifier decoding."""


def split_tokens(line):
    """Split a protocol line into whitespace-delimited canonical tokens."""
    return line.strip().split()


def parse_int(text, low, high):
    """Parse a signed base-10 integer inside an inclusive range."""
    if not text:
        return None
    start = 1 if text[0] in "+-" else 0
    if start == len(text) or not text[start:].isdigit():
        return None
    value = int(text)
    if value < low or value > high:
        return None
    return value


def valid_id(text):
    """Accept a compact ASCII identifier used as an image key."""
    if not text or len(text) > 16:
        return False
    for char in text:
        if not (char.isalnum() or char in "_-"):
            return False
    return True


def expect_count(tokens, expected):
    """Return true when a command has exactly the required arity."""
    return len(tokens) == expected


def decode_word(text):
    """Normalize a lowercase protocol word without accepting empty text."""
    if not text:
        return None
    return text.lower()
