"""Line tokenizer and strict primitive decoders for the PaintPal protocol."""

MAX_TOKENS = 16


def tokenize(line):
    """Split a non-empty protocol line on arbitrary ASCII whitespace."""
    if not line or not line.strip():
        return []
    return line.strip().split()


def is_identifier(tok, limit=16):
    """Accept a compact ASCII identifier without reflection or escapes."""
    if not tok or len(tok) > limit:
        return False
    for ch in tok:
        if not (ch.isascii() and (ch.isalnum() or ch in "_-")):
            return False
    return True


def decode_int(tok):
    """Decode a base-10 integer, rejecting signs, blanks, and overflow."""
    if not tok or len(tok) > 9:
        return None
    first = tok[0]
    if first == "-" or first == "+":
        return None
    for ch in tok:
        if ch < "0" or ch > "9":
            return None
    return int(tok)


def decode_bounded(tok, low, high):
    """Return (value, error_code) for an inclusive integer range."""
    value = decode_int(tok)
    if value is None:
        return None, "ERR BAD_VALUE"
    if value < low or value > high:
        return None, "ERR BAD_VALUE"
    return value, None


def split_key_value(tok):
    """Split one compact key=value token into a validated pair."""
    if "=" not in tok:
        return None, None
    key, value = tok.split("=", 1)
    if not key or not value:
        return None, None
    return key, value


def decode_choice(tok, choices):
    """Return a canonical enum token or a typed error string."""
    if tok is None:
        return None, "ERR BAD_VALUE"
    for choice in choices:
        if tok == choice:
            return choice, None
    return None, "ERR BAD_VALUE"


def ensure_arity(tokens, low, high):
    """Validate an argument count inclusive, returning a status string."""
    count = len(tokens) - 1
    if count < low or count > high:
        return "ERR BAD_SYNTAX"
    return None
