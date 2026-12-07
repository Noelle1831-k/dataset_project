"""Line tokenizer and strict scalar parsers for the assessment protocol."""

MAX_WORD = 24
MAX_SPORT = 16
MAX_TOKEN = 32


def tokenize(line):
    """Split one protocol line into whitespace separated tokens."""
    return line.split()


def is_word(text, max_len):
    """Word tokens start with a letter and hold letters, digits, '_' or '-'."""
    if len(text) < 1 or len(text) > max_len:
        return False
    first = text[0]
    if not ((first >= "a" and first <= "z") or (first >= "A" and first <= "Z")):
        return False
    idx = 1
    while idx < len(text):
        ch = text[idx]
        if (ch >= "a" and ch <= "z") or (ch >= "A" and ch <= "Z"):
            idx += 1
            continue
        if ch >= "0" and ch <= "9":
            idx += 1
            continue
        if ch == "_" or ch == "-":
            idx += 1
            continue
        return False
    return True


def parse_int(text):
    """Parse an optional-sign decimal integer, returning None when invalid."""
    if len(text) == 0:
        return None
    idx = 0
    sign = 1
    if text[0] == "-":
        sign = -1
        idx = 1
    if idx >= len(text):
        return None
    value = 0
    while idx < len(text):
        ch = text[idx]
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > 1000000000000:
            return None
        idx += 1
    return sign * value


def parse_bounded(text, low, high):
    """Parse an integer and require it to fall inside [low, high]."""
    value = parse_int(text)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def parse_id(text):
    """Parse a positive identifier used for record keys."""
    value = parse_int(text)
    if value is None or value < 1 or value > 1000000000:
        return None
    return value


def command_of(tokens):
    """Normalized verb of a token list (empty string when absent)."""
    if len(tokens) == 0:
        return ""
    return tokens[0].upper()
