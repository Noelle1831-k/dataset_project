"""Line tokenizer plus strict integer and identifier validators."""

MAX_TOKENS = 24
ID_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")
DIGITS = set("0123456789")


class LexError(Exception):
    """Raised when a raw line cannot be decoded into a command frame."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a raw input line on whitespace, returning an empty list for blanks."""
    text = line.strip()
    if not text:
        return []
    return text.split()


def decode_frame(line):
    """Return (command, tokens) where command is upper-case and tokens are raw."""
    tokens = tokenize(line)
    if not tokens:
        return None, []
    return tokens[0].upper(), tokens[1:]


def parse_int(raw, low, high):
    """Decode a strictly ASCII signed integer inside the inclusive bounds."""
    if raw is None or raw == "":
        raise LexError("BAD_ARG")
    body = raw
    if raw[0] == "+" or raw[0] == "-":
        body = raw[1:]
    if body == "":
        raise LexError("BAD_ARG")
    for ch in body:
        if ch not in DIGITS:
            raise LexError("BAD_ARG")
    value = int(raw, 10)
    if value < low or value > high:
        raise LexError("BAD_ARG")
    return value


def parse_pairs(tokens, allowed):
    """Decode `key=value` tokens, rejecting unknown, empty or duplicated keys."""
    pairs = {}
    if len(tokens) > MAX_TOKENS:
        raise LexError("SYNTAX")
    for tok in tokens:
        if tok.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = tok.split("=")
        if key == "" or value == "":
            raise LexError("SYNTAX")
        if key not in allowed:
            raise LexError("BAD_ARG")
        if key in pairs:
            raise LexError("SYNTAX")
        pairs[key] = value
    return pairs


def valid_id(value):
    """Identifiers are short and drawn from a fixed ASCII alphabet."""
    if value is None or len(value) < 1 or len(value) > 12:
        return False
    for ch in value:
        if ch not in ID_CHARS:
            return False
    return True


def valid_label(value, limit):
    """Titles and tags are printable, space-free tokens of bounded length."""
    if value is None or len(value) < 1 or len(value) > limit:
        return False
    for ch in value:
        if ord(ch) < 33 or ord(ch) > 126 or ch == "=":
            return False
    return True
