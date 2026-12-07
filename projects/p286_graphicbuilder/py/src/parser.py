"""Strict token and integer parsing for the scene protocol."""


def parse_int(text):
    """Parse an optionally signed decimal integer without permissive suffixes."""
    if not text:
        raise ValueError("empty integer")
    start = 0
    if text[0] in "+-":
        start = 1
    if start == len(text):
        raise ValueError("sign only")
    index = start
    while index < len(text):
        if text[index] < "0" or text[index] > "9":
            raise ValueError("non-digit")
        index += 1
    return int(text)


def split_line(line):
    """Return an uppercased command and its raw argument tokens."""
    stripped = line.strip()
    if not stripped:
        return None
    tokens = stripped.split()
    return tokens[0].upper(), tokens[1:]


def require_count(args, expected):
    """Guard exact command arity."""
    return len(args) == expected


def integer_args(args):
    """Convert all argument tokens or signal a syntax failure."""
    values = []
    try:
        for token in args:
            values.append(parse_int(token))
    except ValueError:
        return None
    return values


def within(value, low, high):
    """Inclusive numeric domain check."""
    return low <= value <= high
