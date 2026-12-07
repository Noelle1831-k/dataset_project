"""Line tokenizer and strict scalar validators for the ExpenseAnalyzer protocol."""

ID_MAX = 16
CATEGORY_MAX = 24
AMOUNT_MAX = 100000000
BUDGET_MAX = 1000000000


class LexError(Exception):
    """A recoverable protocol error carrying a stable ERR code."""

    def __init__(self, code, detail=""):
        super().__init__(detail or code)
        self.code = code
        self.detail = detail


def split_line(line):
    """Trim a raw input line and return whitespace-separated tokens."""
    return line.strip().split()


def decode(line):
    """Return (uppercase command, argument tokens) or raise LexError."""
    tokens = split_line(line)
    if not tokens:
        raise LexError("SYNTAX", "empty command")
    return tokens[0].upper(), tokens[1:]


def _is_name_char(ch):
    return ch.isascii() and (ch.isalnum() or ch == "_" or ch == "-")


def parse_name(text, maximum, label):
    """Validate an identifier/category and return it unchanged."""
    if not text or len(text) > maximum:
        raise LexError("DOMAIN", label)
    for ch in text:
        if not _is_name_char(ch):
            raise LexError("DOMAIN", label)
    return text


def parse_int(text, low, high, label="integer"):
    """Parse a plain base-10 signed integer within inclusive bounds."""
    if not text:
        raise LexError("ARGS", label)
    body = text[1:] if text[0] == "-" else text
    if not body or not body.isascii() or not body.isdigit():
        raise LexError("ARGS", label)
    value = int(text, 10)
    if value < low or value > high:
        raise LexError("DOMAIN", label)
    return value


def require_arity(tokens, expected):
    """Validate an exact argument count."""
    if len(tokens) != expected:
        raise LexError("ARGS", "arity")
    return tokens
