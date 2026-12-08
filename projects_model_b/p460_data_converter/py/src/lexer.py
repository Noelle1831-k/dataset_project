"""Tokenization and primitive decoders for the converter protocol."""

INT_MIN = -1000000000
INT_MAX = 1000000000
FORMATS = ("csv", "json", "xml")
TYPES = ("int", "str", "bool")


def tokenize(line):
    """Split a command line into whitespace-delimited tokens."""
    return line.strip().split()


def split_list(text):
    """Split a comma list without silently dropping empty fields."""
    return text.split(",")


def parse_int(text, lo=INT_MIN, hi=INT_MAX):
    """Decode an optional-minus decimal integer inside inclusive bounds."""
    if not text:
        return None
    body = text[1:] if text[0] == "-" else text
    if not body or not body.isdigit():
        return None
    value = 0
    for ch in body:
        value = value * 10 + (ord(ch) - 48)
        if value > hi:
            return None
    if text[0] == "-":
        value = -value
    return value if lo <= value <= hi else None


def parse_ident(text, max_len=16):
    """Accept compact ASCII identifiers used by datasets and columns."""
    if not text or len(text) > max_len:
        return None
    for ch in text:
        if not (ch.isascii() and (ch.isalnum() or ch in "_-")):
            return None
    return text


def parse_name(text, max_len=16):
    """Accept identifiers with the protocol's lowercase type suffix syntax."""
    if not text or len(text) > max_len:
        return None
    for ch in text:
        if not (ch.isascii() and (ch.isalnum() or ch in "_")):
            return None
    return text


def parse_format(text):
    """Normalize one of the three supported interchange formats."""
    value = text.lower()
    return value if value in FORMATS else None


def parse_type(text):
    """Normalize a schema type name."""
    value = text.lower()
    return value if value in TYPES else None


def valid_string(text):
    """Validate the conservative string-cell alphabet."""
    if not text or len(text) > 32:
        return False
    allowed = "_.:/ -"
    for ch in text:
        if not (ch.isascii() and (ch.isalnum() or ch in allowed)):
            return False
    return True


def parse_bool(text):
    """Canonicalize the accepted boolean spellings."""
    value = text.lower()
    if value in ("true", "1", "yes"):
        return "true"
    if value in ("false", "0", "no"):
        return "false"
    return None


def trunc_div(total, count):
    """Integer division truncated toward zero, independent of sign."""
    if count <= 0:
        return 0
    if total < 0:
        return -((-total) // count)
    return total // count
