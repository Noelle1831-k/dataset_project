"""Line tokenizer, integer parser and token validation helpers."""

MAX_MINUTES = 1440
MAX_ID_LEN = 24
MAX_DIGITS = 9


def tokenize(line):
    """Split one input line on ASCII whitespace; blank lines yield no tokens."""
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def parse_int(text):
    """Parse an optionally negative base-10 integer without sign surprises."""
    if text is None or len(text) == 0:
        return None
    start = 0
    if text[0] == "-":
        start = 1
    if start >= len(text):
        return None
    for index in range(start, len(text)):
        ch = text[index]
        if ch < "0" or ch > "9":
            return None
    digits = text[start:]
    if len(digits) > MAX_DIGITS:
        return None
    value = int(text)
    if value < -999999999 or value > 999999999:
        return None
    return value


def parse_bounded(text, low, high):
    """Parse a token and enforce an inclusive integer range."""
    value = parse_int(text)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def valid_name(text, limit):
    """Accept short ASCII identifiers made of letters, digits, '-' and '_'."""
    if text is None:
        return False
    size = len(text)
    if size < 1 or size > limit:
        return False
    for ch in text:
        if "a" <= ch <= "z":
            continue
        if "A" <= ch <= "Z":
            continue
        if "0" <= ch <= "9":
            continue
        if ch == "-" or ch == "_":
            continue
        return False
    return True


def valid_id(text):
    return valid_name(text, MAX_ID_LEN)


def valid_category(text):
    return valid_name(text, MAX_ID_LEN)
