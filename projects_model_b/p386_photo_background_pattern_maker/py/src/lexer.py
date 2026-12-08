"""Token decoding and strict lexical validators for the CLI."""

STYLE_BONUS = {"dots": 12, "stripes": 25, "grid": 18, "waves": 30, "chevron": 22}
SHAPE_KINDS = ("circle", "square", "triangle", "star")
HEX_DIGITS = "0123456789ABCDEF"


def tokenize(line):
    """Split a raw line on whitespace."""
    return line.strip().split()


def decode_int(token, low, high):
    """Decode a base-10 integer and enforce an inclusive range."""
    if token is None or token == "":
        return None
    if not token.isdigit():
        return None
    value = int(token)
    if value < low or value > high:
        return None
    return value


def decode_id(token):
    """Validate a short entity identifier."""
    if not token or len(token) > 12:
        return None
    first = token[0]
    if not ("a" <= first <= "z"):
        return None
    for ch in token[1:]:
        if not ("a" <= ch <= "z" or "0" <= ch <= "9" or ch == "_"):
            return None
    return token


def decode_style(token):
    """Return a canonical style name or None."""
    if token is None:
        return None
    return token if token in STYLE_BONUS else None


def decode_shape(token):
    """Return a canonical decorative shape or None."""
    if token is None:
        return None
    return token if token in SHAPE_KINDS else None


def decode_color(token):
    """Decode exactly six hex digits, preserving uppercase canonical form."""
    if not token or len(token) != 6:
        return None
    upper = token.upper()
    for ch in upper:
        if ch not in HEX_DIGITS:
            return None
    return upper
