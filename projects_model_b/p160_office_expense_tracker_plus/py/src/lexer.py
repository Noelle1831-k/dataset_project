"""Protocol tokenization and strict scalar decoding."""

MAX_AMOUNT = 1000000000
MAX_STEPS = 1000
MAX_TOKEN_LEN = 24
_ID_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")
_DIGITS = set("0123456789")


class CommandError(Exception):
    """A recoverable protocol error carrying a stable code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a non-empty input line into canonical whitespace tokens."""
    return line.strip().split()


def expect_arity(tokens, low, high=None):
    """Guard command arity before semantic decoding."""
    high = low if high is None else high
    if len(tokens) < low or len(tokens) > high:
        raise CommandError("SYNTAX")


def decode_id(token, field="id"):
    """Decode a bounded ASCII identifier token."""
    if not token or len(token) > MAX_TOKEN_LEN or any(ch not in _ID_CHARS for ch in token):
        raise CommandError("ARG")
    return token


def decode_category(token):
    """Decode a category name without wildcard expansion."""
    return decode_id(token, "category")


def decode_scope(token):
    """Allow either a category name or the reporting wildcard."""
    if token == "*":
        return "*"
    return decode_category(token)


def _decode_unsigned(token, maximum):
    if not token or len(token) > 10 or any(ch not in _DIGITS for ch in token):
        raise CommandError("ARG")
    value = int(token, 10)
    if value < 0 or value > maximum:
        raise CommandError("RANGE")
    return value


def decode_amount(token, field="amount_cents"):
    """Decode a non-negative cent value."""
    return _decode_unsigned(token, MAX_AMOUNT)


def decode_steps(token):
    """Decode a bounded rollback step count."""
    return _decode_unsigned(token, MAX_STEPS)


def decode_top(token):
    """Decode a bounded leaderboard size."""
    return _decode_unsigned(token, MAX_STEPS)


def parse_line(line):
    """Return (command, argument tokens) or raise a recoverable error."""
    tokens = tokenize(line)
    if not tokens:
        raise CommandError("SYNTAX")
    command = tokens[0].upper()
    if not command.isascii() or not command.isalpha():
        raise CommandError("SYNTAX")
    return command, tokens[1:]
