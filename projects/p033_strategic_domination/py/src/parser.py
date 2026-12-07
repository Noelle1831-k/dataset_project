"""Line tokenization and strict non-negative integer parsing."""


def tokenize(line):
    """Split a raw protocol line into whitespace-delimited tokens."""
    return line.strip().split()


def parse_uint(text):
    """Parse a base-10 non-negative integer, or return None."""
    if not text or not text.isdigit():
        return None
    value = int(text)
    if value < 0:
        return None
    return value


def parse_signed(text):
    """Parse an optionally signed integer without raising exceptions."""
    if not text:
        return None
    sign = 1
    body = text
    if body[0] in ("+", "-"):
        if body[0] == "-":
            sign = -1
        body = body[1:]
    if not body or not body.isdigit():
        return None
    return sign * int(body)


def parse_command(line):
    """Return an upper-cased command and its argument tokens."""
    tokens = tokenize(line)
    if not tokens:
        return None, []
    return tokens[0].upper(), tokens[1:]


def require_arity(args, count):
    """Check exact argument count and return a boolean."""
    return len(args) == count
