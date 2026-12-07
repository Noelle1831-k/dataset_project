"""Small strict token and integer parsers for the Puzzle Blast protocol."""

import re

_INTEGER = re.compile(r"^[+-]?[0-9]+$")


def tokenize(line):
    """Split a command line without accepting quoted or empty arguments."""
    return line.strip().split()


def parse_int(text):
    """Return a base-10 integer, or None when the token is not exact."""
    if text is None or _INTEGER.fullmatch(text) is None:
        return None
    try:
        return int(text, 10)
    except ValueError:
        return None


def in_range(value, low, high):
    """Inclusive domain check that also rejects failed parses."""
    if value is None:
        return False
    return low <= value <= high


def parse_command(line):
    """Return an upper-case verb and its untouched argument tokens."""
    parts = tokenize(line)
    if len(parts) == 0:
        return "", []
    verb = parts[0].upper()
    args = parts[1:]
    return verb, args


def parse_ints(args, expected):
    """Parse exactly expected integer arguments, otherwise return None."""
    if len(args) != expected:
        return None
    values = []
    for token in args:
        number = parse_int(token)
        if number is None:
            return None
        values.append(number)
    return values


def parse_best(args):
    """BEST accepts no argument or one bounded positive integer."""
    if len(args) == 0:
        return 3
    if len(args) != 1:
        return None
    count = parse_int(args[0])
    if not in_range(count, 1, 10):
        return None
    return count
