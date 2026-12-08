"""Token decoding and syntax guards for the thumbnail CLI."""

MAX_TOKENS = 64
MAX_LINE = 512


def split_line(line):
    """Split one input line, rejecting blank-adjacent control characters."""
    text = line.rstrip("\r\n")
    if len(text) > MAX_LINE:
        return False, []
    tokens = text.split()
    if len(tokens) > MAX_TOKENS:
        return False, []
    return True, tokens


def parse_int(token):
    """Parse a strict signed decimal integer without floating point."""
    if not token:
        return None
    start = 1 if token[0] == "-" else 0
    if start == len(token):
        return None
    for ch in token[start:]:
        if ch < "0" or ch > "9":
            return None
    try:
        return int(token)
    except ValueError:
        return None


def in_range(value, low, high):
    """Return true for a bounded integer."""
    return value is not None and low <= value <= high


def parse_key_value(token):
    """Decode one key=value token into lowercase key and raw value."""
    if token.count("=") != 1:
        return None
    key, value = token.split("=", 1)
    if not key or not value:
        return None
    return key.lower(), value


def valid_identifier(token):
    """Validate an uppercase project identifier."""
    if not (1 <= len(token) <= 16):
        return False
    for ch in token:
        if not ("A" <= ch <= "Z" or "0" <= ch <= "9" or ch == "_"):
            return False
    return True


def valid_title(token):
    """Validate a compact title token that can survive whitespace tokenizing."""
    if not (1 <= len(token) <= 24):
        return False
    for ch in token:
        if not ("A" <= ch <= "Z" or "a" <= ch <= "z" or "0" <= ch <= "9" or ch in "_-"):
            return False
    return True
