"""Token decoding and validation for the sales territory protocol."""

MAX_INT = 100_000_000
STATUS_VALUES = ("active", "inactive")
SORT_VALUES = ("id", "potential", "target", "actual", "score")
ORDER_VALUES = ("asc", "desc")


def split_tokens(line):
    """Split one protocol line into whitespace-delimited tokens."""
    return line.strip().split()


def _word_char(ch):
    """Recognize the ASCII subset used by protocol identifiers."""
    return ("A" <= ch <= "Z") or ("a" <= ch <= "z") or ("0" <= ch <= "9") or ch in "_-"


def parse_uint(token):
    """Decode an unsigned decimal integer, returning None when invalid."""
    if not token or len(token) > 12 or any(ch not in "0123456789" for ch in token):
        return None
    value = int(token)
    return value if 0 <= value <= MAX_INT else None


def valid_ident(token):
    """Accept compact identifier-shaped tokens."""
    if not 1 <= len(token) <= 16:
        return False
    return all(_word_char(ch) for ch in token)


def valid_name(token):
    """Accept a representative name encoded as one token."""
    if not 1 <= len(token) <= 24:
        return False
    return all(_word_char(ch) for ch in token)


def normalize_region(token):
    """Uppercase a region code or return None when it is malformed."""
    if not 2 <= len(token) <= 8:
        return None
    if not all(_word_char(ch) and ch != "_" for ch in token):
        return None
    return token.upper()


def parse_kv(token):
    """Decode a lowercase key=value pair; return (key, value) or None."""
    if token.count("=") != 1:
        return None
    key, value = token.split("=")
    if not key or not value:
        return None
    return key.lower(), value


def parse_enum(token, allowed):
    """Return the lowercase enum value when it belongs to the allowed set."""
    value = token.lower()
    return value if value in allowed else None
