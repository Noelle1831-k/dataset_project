"""Token scanning, strict integer decoding and identifier validation."""

NAME_MAX = 32
INT_DIGITS = 12


def tokenize(line):
    """Split one protocol line into whitespace separated tokens."""
    return line.split()


def parse_int(token):
    """Decode a strict [-]digits integer or return None when malformed."""
    if token is None:
        return None
    body = token[1:] if token[:1] == "-" else token
    if len(body) == 0 or len(body) > INT_DIGITS:
        return None
    index = 0
    while index < len(body):
        ch = body[index]
        if ch < "0" or ch > "9":
            return None
        index += 1
    return int(token)


def parse_range(token, low, high):
    """Decode an integer constrained to the inclusive range [low, high]."""
    value = parse_int(token)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def is_name(token):
    """Identifiers are 1..32 ASCII alphanumerics plus underscore and dash."""
    if token is None or len(token) == 0 or len(token) > NAME_MAX:
        return False
    for ch in token:
        lower = "a" <= ch <= "z"
        upper = "A" <= ch <= "Z"
        digit = "0" <= ch <= "9"
        if not (lower or upper or digit or ch == "_" or ch == "-"):
            return False
    return True


def has_arity(tokens, count):
    """True when the command line carries exactly count arguments."""
    return len(tokens) - 1 == count
