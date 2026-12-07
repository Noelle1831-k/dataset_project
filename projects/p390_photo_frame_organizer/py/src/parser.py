"""Line tokenizer and strict primitive parsers."""

LOWER = "abcdefghijklmnopqrstuvwxyz"
DIGITS = "0123456789"
IDENT_EXTRA = "_"
CMD_CHARS = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"


def tokenize(line):
    """Split a raw line on whitespace, dropping empty fragments."""
    parts = []
    chunk = ""
    for ch in line:
        if ch == " " or ch == "\t" or ch == "\r" or ch == "\n":
            if len(chunk) > 0:
                parts.append(chunk)
                chunk = ""
        else:
            chunk += ch
    if len(chunk) > 0:
        parts.append(chunk)
    return parts


def is_digit(ch):
    return ch in DIGITS


def is_lower_ident(text):
    """Identifiers: lowercase letters, digits and underscore, non-empty."""
    if len(text) == 0:
        return False
    if not (text[0] in LOWER):
        return False
    for ch in text:
        if ch not in LOWER and ch not in DIGITS and ch not in IDENT_EXTRA:
            return False
    return True


def is_command_word(text):
    if len(text) == 0:
        return False
    for ch in text:
        if ch not in CMD_CHARS and ch not in IDENT_EXTRA:
            return False
    return True


def parse_int(text):
    """Return (value, ok). Rejects signs, spaces and overflow beyond 12 digits."""
    if len(text) == 0:
        return 0, False
    if len(text) > 12:
        return 0, False
    value = 0
    for ch in text:
        if not is_digit(ch):
            return 0, False
        value = value * 10 + (ord(ch) - ord("0"))
    if value > 1000000000000:
        return 0, False
    return value, True


def parse_ranged(text, low, high):
    value, ok = parse_int(text)
    if not ok:
        return 0, False
    if value < low or value > high:
        return 0, False
    return value, True


def wanted_arity(tokens, count):
    return len(tokens) == count


def fail(code):
    return "ERR " + code


def emit(tokens):
    """Join tokens with a single space for stdout."""
    return " ".join(tokens)
