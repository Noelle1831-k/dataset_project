"""Token and numeric validation for the complexity engine."""


def tokenize(line):
    return line.strip().split()


def parse_int(text):
    """Return an int, or None when the token is not a signed decimal integer."""
    text = text.strip()
    if not text:
        return None
    if text[0] in "+-":
        if len(text) == 1 or not text[1:].isdigit():
            return None
    elif not text.isdigit():
        return None
    try:
        return int(text)
    except ValueError:
        return None


def parse_id(text):
    value = parse_int(text)
    if value is None or value < 1 or value > 1000000:
        return None
    return value


def valid_name(name):
    if not 1 <= len(name) <= 32:
        return False
    allowed = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_:./-"
    for char in name:
        if char not in allowed:
            return False
    return True


def metrics(tokens):
    """Parse loc, cc, dup and enforce their inclusive ranges."""
    if len(tokens) != 3:
        return None
    loc = parse_int(tokens[0])
    cc = parse_int(tokens[1])
    dup = parse_int(tokens[2])
    if loc is None or cc is None or dup is None:
        return None
    if loc < 1 or loc > 1000000 or cc < 1 or cc > 1000000 or dup < 0 or dup > 10000:
        return "VALUE"
    return (loc, cc, dup)
