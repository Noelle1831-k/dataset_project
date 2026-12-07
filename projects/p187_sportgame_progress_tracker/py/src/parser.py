"""Token parsing and range validation for the progress tracker CLI."""

MIN_ID = 1
MAX_ID = 999999
MIN_SCORE = 0
MAX_SCORE = 1000
MIN_MINUTES = 0
MAX_MINUTES = 600
MIN_STAT = 0
MAX_STAT = 100
MIN_RANK = 1
MAX_RANK = 1000
MAX_ENTRIES = 5000
MAX_HISTORY = 200


class CommandError(Exception):
    """Carries a stable machine readable error code."""

    def __init__(self, code):
        Exception.__init__(self, code)
        self.code = code


def parse_int(token):
    """Parse a strictly non-negative integer token, else ERR ARG."""
    if token is None:
        raise CommandError("ERR SYNTAX")
    body = token
    if body.startswith("+"):
        body = body[1:]
    if len(body) == 0:
        raise CommandError("ERR ARG")
    idx = 0
    while idx < len(body):
        ch = body[idx]
        if ch < "0" or ch > "9":
            raise CommandError("ERR ARG")
        idx += 1
    return int(body)


def parse_bounded(token, low, high):
    """Parse an integer and enforce an inclusive range."""
    value = parse_int(token)
    if value < low or value > high:
        raise CommandError("ERR RANGE")
    return value


def parse_word(token, code, max_len, digits):
    """Validate a lowercase identifier token."""
    if token is None or len(token) < 1 or len(token) > max_len:
        raise CommandError(code)
    idx = 0
    while idx < len(token):
        ch = token[idx]
        if ch >= "a" and ch <= "z":
            idx += 1
            continue
        if digits and ch >= "0" and ch <= "9":
            idx += 1
            continue
        raise CommandError(code)
    return token


def expect_arity(tokens, count):
    """Reject command lines whose argument count differs."""
    if len(tokens) != count:
        raise CommandError("ERR SYNTAX")


def split_tokens(line):
    """Whitespace tokenizer that tolerates repeated separators."""
    return line.split()
