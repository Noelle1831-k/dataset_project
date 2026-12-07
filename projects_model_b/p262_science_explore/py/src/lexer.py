"""Line tokenizer plus typed numeric/token decoders for the lab protocol."""

MAX_ID_LEN = 16
DECIMAL_DIGIT_CAP = 12


class LexError(Exception):
    """Raised when a token cannot be decoded into a legal field."""

    def __init__(self, code, detail=""):
        super().__init__(code)
        self.code = code
        self.detail = detail


def split_line(raw):
    """Split one raw stdin line into stripped, whitespace-separated tokens."""
    return raw.strip().split()


def decode_int(token, low, high, code="RANGE"):
    """Decode a bounded decimal integer token, sign handled explicitly."""
    if token is None or token == "":
        raise LexError("SYNTAX", "empty-number")
    body = token[1:] if token[0] in "+-" else token
    if body == "" or not body.isascii() or not body.isdigit():
        raise LexError("SYNTAX", "not-integer")
    if len(body) > DECIMAL_DIGIT_CAP:
        raise LexError("RANGE", "too-long")
    value = int(token)
    if value < low or value > high:
        raise LexError(code, "out-of-bounds")
    return value


def decode_id(token):
    """Decode a canonical identifier: ASCII letter head, then alnum/underscore."""
    if token is None or token == "" or len(token) > MAX_ID_LEN:
        raise LexError("BAD_ID", "length")
    head = token[0]
    if not head.isascii() or not head.isalpha():
        raise LexError("BAD_ID", "head")
    for ch in token:
        if not ch.isascii():
            raise LexError("BAD_ID", "char")
        if not (ch.isalnum() or ch == "_"):
            raise LexError("BAD_ID", "char")
    if " " in token or "\t" in token:
        raise LexError("BAD_ID", "char")
    return token


def decode_keyword(token, allowed, code="BAD_VALUE"):
    """Decode a token that must belong to a fixed vocabulary set."""
    if token is None or token not in allowed:
        raise LexError(code, "vocab")
    return token


def decode_command(token, allowed):
    """Decode the leading verb, distinguishing unknown verbs from bad values."""
    if token is None:
        raise LexError("SYNTAX", "missing-verb")
    if token not in allowed:
        raise LexError("UNKNOWN_CMD", "verb")
    return token


def expect_arity(tokens, arity):
    """Guard that a token list has exactly the required field count."""
    if len(tokens) != arity:
        raise LexError("ARG_COUNT", "expected=%d" % (arity - 1))
    return tokens
