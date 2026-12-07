"""Line tokenizer and strict integer argument decoders."""

COMMANDS = {"REGISTER", "UPDATE", "REMOVE", "ROLLBACK", "INSPECT", "FILTER", "REPORT"}


def tokenize(line):
    """Split a protocol line on ASCII whitespace."""
    return [piece for piece in line.strip().split() if piece]


def command_of(tokens):
    """Return a recognized uppercase command or None."""
    if not tokens:
        return None
    name = tokens[0]
    return name if name in COMMANDS else None


def parse_uint(token, limit):
    """Decode a plain non-negative decimal token, bounded by limit."""
    if not token or len(token) > 14:
        return None
    for char in token:
        if char < "0" or char > "9":
            return None
    value = int(token)
    if value < 0 or value > limit:
        return None
    return value


def valid_id(token):
    """Validate the compact document identifier alphabet."""
    if not token or len(token) > 16:
        return False
    for char in token:
        if not (("a" <= char <= "z") or ("0" <= char <= "9") or char in "_-"):
            return False
    return True


def valid_category(token):
    """Validate a category label, with '*' reserved for filters."""
    if not token or len(token) > 12:
        return False
    for char in token:
        if not (("a" <= char <= "z") or ("0" <= char <= "9")):
            return False
    return True


def decode_amount(token):
    return parse_uint(token, 1000000000000)


def decode_retention(token):
    return parse_uint(token, 36500)


def decode_security(token):
    value = parse_uint(token, 5)
    return value if value is not None and value >= 1 else None


def decode_steps(token):
    value = parse_uint(token, 1000)
    return value if value is not None and value >= 1 else None


def decode_day(token):
    return parse_uint(token, 36500)


def decode_topk(token):
    value = parse_uint(token, 10)
    return value if value is not None and value >= 1 else None


def decode_limit(token):
    value = parse_uint(token, 100)
    return value if value is not None else None
