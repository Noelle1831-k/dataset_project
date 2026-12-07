"""Line tokenizer and canonical scalar decoders for the expense engine."""

MAX_AMOUNT = 1000000000
MAX_ID_LEN = 16
MAX_CATEGORY_LEN = 20


class LexError(ValueError):
    """A recoverable protocol error carrying a stable error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def _is_word_char(ch):
    return ch.isascii() and (ch.isalnum() or ch == "_")


def _word(token, maximum, code):
    if not token or len(token) > maximum:
        raise LexError(code)
    index = 0
    while index < len(token):
        if not _is_word_char(token[index]):
            raise LexError(code)
        index += 1
    return token.lower()


def tokenize(line):
    """Split a protocol line, returning an empty list for blank input."""
    return line.strip().split()


def command_of(tokens):
    """Return an uppercase command name or fail on a non-word token."""
    if not tokens:
        raise LexError("SYNTAX")
    head = tokens[0]
    if not head.isascii() or not head.isalpha():
        raise LexError("SYNTAX")
    return head.upper()


def decode_id(token):
    """Decode a canonical expense identifier."""
    return _word(token, MAX_ID_LEN, "BAD_ID")


def decode_category(token):
    """Decode a canonical budget category."""
    return _word(token, MAX_CATEGORY_LEN, "BAD_CATEGORY")


def decode_int(token, low, high, code):
    """Decode a bounded base-10 integer without accepting signs or spaces."""
    if not token:
        raise LexError(code)
    if not token.isascii() or not token.isdigit():
        raise LexError(code)
    value = int(token, 10)
    if value < low or value > high:
        raise LexError(code)
    return value


def decode_amount(token):
    """Decode a non-negative cent amount."""
    return decode_int(token, 0, MAX_AMOUNT, "BAD_AMOUNT")


def decode_steps(token):
    """Decode a positive rollback depth."""
    return decode_int(token, 1, 1000, "BAD_STEPS")


def decode_k(token):
    """Decode a leaderboard width."""
    return decode_int(token, 1, 10000, "BAD_K")
