"""Line tokenizer and primitive decoders for the QuickSearch protocol."""

MAX_VALUE_LEN = 64
MAX_KEY_LEN = 16
INT_TEXT_LIMIT = 10


def parse_line(raw_line):
    """Split a raw input line into an upper-case command and argument tokens."""
    tokens = raw_line.strip().split()
    if not tokens:
        return None, []
    return tokens[0].upper(), tokens[1:]


def is_ascii_token(value):
    """Accept compact printable ASCII values only."""
    if not value:
        return False
    for char in value:
        if ord(char) < 33 or ord(char) > 126:
            return False
    return True


def valid_text(value, limit):
    """Validate a required text argument and its field-specific length."""
    return is_ascii_token(value) and len(value) <= limit


def decode_pairs(tokens):
    """Decode unique key=value tokens into a lower-case dictionary."""
    pairs = {}
    for token in tokens:
        equals = token.find("=")
        if equals <= 0 or equals != token.rfind("=") or equals == len(token) - 1:
            return None, "SYNTAX"
        key = token[:equals].lower()
        value = token[equals + 1:]
        if len(key) > MAX_KEY_LEN or not all(("a" <= ch <= "z") or ch == "_" for ch in key):
            return None, "SYNTAX"
        if len(value) > MAX_VALUE_LEN or not is_ascii_token(value):
            return None, "SYNTAX"
        if key in pairs:
            return None, "SYNTAX"
        pairs[key] = value
    return pairs, None


def decode_int(text, low, high):
    """Strictly decode a bounded decimal integer, accepting a leading minus."""
    if not text or len(text) > INT_TEXT_LIMIT:
        return None, "RANGE"
    index = 1 if text[0] == "-" else 0
    if index == len(text):
        return None, "SYNTAX"
    for char in text[index:]:
        if char < "0" or char > "9":
            return None, "SYNTAX"
    value = int(text)
    if value < low or value > high:
        return None, "RANGE"
    return value, None


def lower_token(value):
    """Return an ASCII-normalized token used for search and sorting."""
    return value.lower()
