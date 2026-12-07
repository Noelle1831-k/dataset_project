"""Line tokenizer plus strict scalar decoders used by every command."""
ID_MAX = 16
INT_MAX_DIGITS = 18


def split_line(line):
    """Whitespace split; blank lines yield an empty list."""
    return line.strip().split()


def command_name(token):
    """Canonical upper-case verb for table dispatch."""
    return token.upper() if token else ""


def _ascii_alnum(ch):
    return ("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9") or ch == "_"


def parse_int(token, lo, hi):
    """Strict decimal decode with inclusive bounds; None when malformed."""
    if not token:
        return None
    body = token[1:] if token[0] == "-" else token
    if not body or len(body) > INT_MAX_DIGITS:
        return None
    for ch in body:
        if not ("0" <= ch <= "9"):
            return None
    value = int(token)
    if value < lo or value > hi:
        return None
    return value


def valid_id(token):
    """Normalise an entity identifier to lowercase, or None if invalid."""
    if not token or len(token) > ID_MAX:
        return None
    for ch in token:
        if not _ascii_alnum(ch):
            return None
    return token.lower()


def parse_kind(token):
    """Decode an artistic filter name; None for unknown filters."""
    kinds = ("BLUR", "SHARPEN", "POSTERIZE", "GRAIN", "EDGE")
    upper = token.upper()
    if upper not in kinds:
        return None
    return upper
