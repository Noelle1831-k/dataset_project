"""Line tokenization and strict token validation for SecureCam."""

MAX_ID_LEN = 16
MAX_ZONE_LEN = 12
INT_ABS_LIMIT = 1_000_000_000


def tokenize(line):
    """Split a protocol line into whitespace-separated tokens."""
    return line.strip().split()


def parse_int(token):
    """Return a bounded base-10 integer, or None for malformed input."""
    if not token or len(token) > 12:
        return None
    body = token[1:] if token[0] in "+-" else token
    if not body or not body.isascii() or not body.isdigit():
        return None
    value = int(token, 10)
    if abs(value) > INT_ABS_LIMIT:
        return None
    return value


def clean_id(token):
    """Normalize and validate a camera identifier."""
    cid = token.lower()
    if not 1 <= len(cid) <= MAX_ID_LEN:
        return None
    for ch in cid:
        if not ("a" <= ch <= "z" or "0" <= ch <= "9" or ch in "-_"):
            return None
    return cid


def clean_zone(token):
    """Normalize and validate a zone name."""
    zone = token.lower()
    if not 1 <= len(zone) <= MAX_ZONE_LEN:
        return None
    for ch in zone:
        if not ("a" <= ch <= "z" or "0" <= ch <= "9" or ch == "-"):
            return None
    return zone


def parse_pairs(tokens, allowed):
    """Decode key=value tokens, rejecting unknown and duplicate keys."""
    result = {}
    for token in tokens:
        if token.count("=") != 1:
            return None, "ERR BAD_KEY"
        key, value = token.split("=", 1)
        key = key.lower()
        if key not in allowed or key in result or value == "":
            return None, "ERR BAD_KEY"
        result[key] = value
    return result, None


def command_parts(line):
    """Return command and argument tokens without inventing empty tokens."""
    parts = tokenize(line)
    if not parts:
        return None, []
    return parts[0].upper(), parts[1:]
