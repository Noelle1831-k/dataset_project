"""Line tokenizer and scalar parsers for the folder size analyzer."""

MAX_NAME = 64
INT_LIMIT = 2000000000


def tokenize(line):
    """Split a raw stdin line into whitespace separated tokens."""
    return line.strip().split()


def parse_int(text):
    """Parse an optionally signed decimal integer, or None when malformed."""
    if text is None or len(text) == 0:
        return None
    body = text
    sign = 1
    if body[0] == "-":
        sign = -1
        body = body[1:]
    elif body[0] == "+":
        body = body[1:]
    if len(body) == 0 or len(body) > 12:
        return None
    value = 0
    for ch in body:
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > INT_LIMIT:
            return None
    return sign * value


def parse_nonneg(text):
    """Parse a non-negative integer, rejecting sign tricks such as -0."""
    value = parse_int(text)
    if value is None or value < 0:
        return None
    return value


def parse_id(text):
    """Folder identifiers are strictly positive."""
    value = parse_int(text)
    if value is None or value <= 0:
        return None
    return value


def parse_parent(text):
    """The dash token denotes a root folder; otherwise a positive id."""
    if text == "-":
        return 0
    return parse_id(text)


def valid_name(text):
    """Names are printable, slash free and at most MAX_NAME characters."""
    if text is None or len(text) == 0 or len(text) > MAX_NAME:
        return False
    for ch in text:
        code = ord(ch)
        if code < 33 or code > 126 or ch == "/":
            return False
    return True


def command_of(tokens):
    """Return the upper-cased command word, or an empty string."""
    if not tokens:
        return ""
    return tokens[0].upper()
