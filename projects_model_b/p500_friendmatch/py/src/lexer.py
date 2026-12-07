"""Token decoding and syntax validation for the FriendMatch protocol."""


class LexError(Exception):
    """Raised when a command token or field is malformed."""


def tokenize(line):
    """Split a non-empty protocol line into whitespace tokens."""
    return line.strip().split()


def decode_word(text, low=2, high=12):
    """Validate a canonical lower-case word token."""
    word = text.lower()
    if len(word) < low or len(word) > high:
        raise LexError("BAD_ARG")
    for char in word:
        if not (char.isalnum() or char == "-"):
            raise LexError("BAD_ARG")
    return word


def decode_id(text):
    """Validate a case-sensitive profile identifier."""
    if len(text) < 2 or len(text) > 12:
        raise LexError("BAD_ARG")
    for char in text:
        if not (char.isalnum() or char == "_"):
            raise LexError("BAD_ARG")
    return text


def decode_int(text, low, high):
    """Decode a plain non-negative decimal integer in an inclusive range."""
    if not text.isdigit() or len(text) > 6:
        raise LexError("BAD_ARG")
    value = int(text)
    if value < low or value > high:
        raise LexError("BAD_ARG")
    return value


def decode_interests(text):
    """Decode a comma-separated unique interest list."""
    raw = text.split(",")
    if len(raw) < 1 or len(raw) > 8:
        raise LexError("BAD_ARG")
    values = []
    for item in raw:
        value = decode_word(item)
        if value in values:
            raise LexError("BAD_ARG")
        values.append(value)
    return tuple(values)


def require_arity(args, count):
    """Enforce the exact argument count for a routed command."""
    if len(args) != count:
        raise LexError("BAD_ARG")
    return args
