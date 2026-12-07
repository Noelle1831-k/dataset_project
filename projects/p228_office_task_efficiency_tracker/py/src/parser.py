"""Tokenizer and strict scalar parsers for the task tracker protocol."""

MAX_INT = 1000000000
MAX_WORD = 32
WORD_CHARS = set(
    "abcdefghijklmnopqrstuvwxyz"
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "0123456789_.-"
)


def tokenize(line):
    """Split a raw input line into whitespace-free command tokens."""
    return line.strip().split()


def is_word(token):
    """A protocol word is a bounded, non-empty run of safe characters."""
    if len(token) == 0 or len(token) > MAX_WORD:
        return False
    for ch in token:
        if ch not in WORD_CHARS:
            return False
    return True


def parse_int(token):
    """Parse a signed decimal integer; return None on syntax or range failure."""
    if len(token) == 0 or len(token) > 12:
        return None
    idx = 0
    sign = 1
    if token[0] == "-":
        sign = -1
        idx = 1
    elif token[0] == "+":
        idx = 1
    if idx >= len(token):
        return None
    total = 0
    while idx < len(token):
        ch = token[idx]
        if ch < "0" or ch > "9":
            return None
        total = total * 10 + (ord(ch) - 48)
        if total > MAX_INT:
            return None
        idx += 1
    return sign * total


def parse_nonneg(token):
    """Non-negative integer argument (days, minutes, budgets)."""
    value = parse_int(token)
    if value is None or value < 0:
        return None
    return value


def parse_positive(token):
    """Strictly positive integer argument (estimates, limits)."""
    value = parse_int(token)
    if value is None or value <= 0:
        return None
    return value


def parse_filter(token):
    """Return (ok, value); value None means the '*' wildcard."""
    if token == "*":
        return True, None
    if is_word(token):
        return True, token
    return False, None


def parse_exact(args, count):
    """Validate an argument vector length before command-specific parsing."""
    if len(args) != count:
        return False
    for arg in args:
        if not is_word(arg):
            return False
    return True
