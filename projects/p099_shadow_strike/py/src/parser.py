"""Strict line tokenizer and integer parsing helpers."""


class CommandError(Exception):
    """A recoverable command error carrying a stable output code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a raw input line into whitespace-delimited tokens."""
    return line.strip().split()


def valid_name(token):
    """Accept a bounded ASCII identifier or zone name."""
    if len(token) < 1 or len(token) > 24:
        return False
    for ch in token:
        if not (ch.isascii() and (ch.isalnum() or ch == "_")):
            return False
    return True


def parse_int(token):
    """Parse an optional signed decimal without accepting junk."""
    if not token:
        raise CommandError("SYNTAX")
    sign = 1
    body = token
    if token[0] in "+-":
        if token[0] == "-":
            sign = -1
        body = token[1:]
    if not body or not body.isascii() or not body.isdigit():
        raise CommandError("SYNTAX")
    value = sign * int(body)
    if abs(value) > 1000000000:
        raise CommandError("RANGE")
    return value


def bounded_int(token, low, high, code="RANGE"):
    """Parse an integer and enforce an inclusive domain."""
    value = parse_int(token)
    if value < low or value > high:
        raise CommandError(code)
    return value


def require_count(tokens, count):
    """Require exactly `count` operands after the command word."""
    if len(tokens) - 1 != count:
        raise CommandError("ARGS")
