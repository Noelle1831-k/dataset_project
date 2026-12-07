"""Line tokenizer and integer/argument parsing helpers."""

CLASS_CODES = ("STD", "SUP", "DLX")


def tokenize(line):
    return line.strip().split()


def parse_uint(text):
    """Parse a non-negative decimal integer; return None on failure."""
    if text is None or text == "":
        return None
    if not text.isdigit():
        return None
    if len(text) > 12:
        return None
    value = int(text)
    if value < 0:
        return None
    return value


def parse_int_range(text, low, high):
    value = parse_uint(text)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def parse_class(text):
    if text is None:
        return None
    if text in CLASS_CODES:
        return text
    return None


def parse_name(text):
    """Guest or staff names: alnum plus '_' and '-', max 24 chars."""
    if text is None:
        return None
    if len(text) < 1 or len(text) > 24:
        return None
    ok = True
    for ch in text:
        if ch.isalnum():
            continue
        if ch == "_" or ch == "-":
            continue
        ok = False
    if not ok:
        return None
    return text


def expect_tokens(tokens, count):
    """Return True when the token count matches exactly."""
    if tokens is None:
        return False
    return len(tokens) == count


def next_room_id(rooms):
    """Deterministic next room identifier from current room count."""
    return "R" + str(len(rooms) + 1)
