"""ASCII line tokenizer and scalar decoders for the TimeTrack protocol."""

MAX_DIGITS = 9
IDENT_MAX = 12
CATEGORY_MIN = 2
CATEGORY_MAX = 8


class LexError(Exception):
    """Carries a stable protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a protocol line on ASCII whitespace."""
    return line.split()


def _ascii_digits(text):
    return bool(text) and all("0" <= ch <= "9" for ch in text)


def decode_int(text, low, high):
    """Decode a bounded base-10 integer without float conversion."""
    negative = text.startswith("-")
    body = text[1:] if negative else text
    if not _ascii_digits(body) or len(body) > MAX_DIGITS:
        raise LexError("ERR ARG")
    value = int(text, 10)
    if value < low or value > high:
        raise LexError("ERR RANGE")
    return value


def decode_ident(text):
    """Validate an activity identifier."""
    if not 1 <= len(text) <= IDENT_MAX:
        raise LexError("ERR ARG")
    for ch in text:
        if not ("A" <= ch <= "Z" or "0" <= ch <= "9" or ch in "_-"):
            raise LexError("ERR ARG")
    return text


def decode_category(text):
    """Validate a category token."""
    if not CATEGORY_MIN <= len(text) <= CATEGORY_MAX:
        raise LexError("ERR ARG")
    if not all("A" <= ch <= "Z" for ch in text):
        raise LexError("ERR ARG")
    return text


def parse_options(tokens, allowed):
    """Parse unique key=value options, rejecting unknown or duplicate keys."""
    options = {}
    for token in tokens:
        if token.count("=") != 1:
            raise LexError("ERR SYNTAX")
        key, value = token.split("=", 1)
        if not value or key not in allowed:
            raise LexError("ERR ARG")
        if key in options:
            raise LexError("ERR ARG")
        options[key] = value
    return options


def require_arity(tokens, expected):
    """Require an exact command arity."""
    if len(tokens) != expected:
        raise LexError("ERR SYNTAX")
