"""Strict token and integer parsing helpers for the VideoMotion protocol."""

MAX_TIME = 1000000
MAX_SCORE = 10000
MAX_ID = 1000000000


class CommandError(Exception):
    """Carries a stable protocol error code without crashing the engine."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokens(line):
    """Split a protocol line into whitespace-delimited tokens."""
    return line.strip().split()


def require_count(items, expected):
    """Enforce an exact command arity, reporting a syntax error."""
    if len(items) != expected:
        raise CommandError("ERR SYNTAX")


def parse_int(text, low, high):
    """Parse a signed decimal integer and enforce an inclusive range."""
    if text is None:
        raise CommandError("ERR ARG")
    raw = text.strip()
    if raw == "":
        raise CommandError("ERR ARG")
    index = 0
    sign = 1
    if raw[0] in "+-":
        sign = -1 if raw[0] == "-" else 1
        index = 1
    if index == len(raw):
        raise CommandError("ERR ARG")
    value = 0
    while index < len(raw):
        ch = raw[index]
        if ch < "0" or ch > "9":
            raise CommandError("ERR ARG")
        value = value * 10 + (ord(ch) - ord("0"))
        if value > 900000000000000000:
            raise CommandError("ERR ARG")
        index += 1
    value *= sign
    if value < low or value > high:
        raise CommandError("ERR ARG")
    return value


def parse_event_args(items):
    """Parse ADD/UPDATE arguments into id, start, end, score."""
    require_count(items, 5)
    ident = parse_int(items[1], 1, MAX_ID)
    start = parse_int(items[2], 0, MAX_TIME)
    end = parse_int(items[3], 0, MAX_TIME)
    score = parse_int(items[4], 0, MAX_SCORE)
    if start >= end:
        raise CommandError("ERR ARG")
    return ident, start, end, score
