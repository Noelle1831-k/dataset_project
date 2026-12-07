"""Line tokenizer plus strictly manual integer / identifier / hex parsing."""

TYPES = ("linear", "radial")
FIELDS = ("type", "angle", "opacity")
METRICS = ("stops", "span", "alpha", "lum")
FILTERS = ("all", "linear", "radial", "dark", "bright")
HEX_DIGITS = "0123456789ABCDEF"


def tokens(line):
    return line.split()


def as_int(tok):
    """Decimal integer with optional leading sign; None on any stray char."""
    if not tok or len(tok) > 9:
        return None
    i = 0
    if tok[0] == "+" or tok[0] == "-":
        i = 1
    if i == len(tok):
        return None
    while i < len(tok):
        ch = tok[i]
        if ch < "0" or ch > "9":
            return None
        i += 1
    return int(tok)


def in_range(value, low, high):
    return value is not None and value >= low and value <= high


def is_ascii_alnum(ch):
    if "0" <= ch <= "9":
        return True
    if "a" <= ch <= "z":
        return True
    return "A" <= ch <= "Z"


def valid_id(tok):
    if len(tok) < 1 or len(tok) > 16:
        return False
    for ch in tok:
        if not (is_ascii_alnum(ch) or ch == "_" or ch == "-"):
            return False
    return True


def norm_hex(tok):
    """Return canonical uppercase hex or None when not exactly 6 hex digits."""
    if len(tok) != 6:
        return None
    out = []
    for ch in tok:
        up = ch.upper()
        if up not in HEX_DIGITS:
            return None
        out.append(up)
    return "".join(out)


def pick(tok, options):
    for opt in options:
        if tok == opt:
            return opt
    return None
