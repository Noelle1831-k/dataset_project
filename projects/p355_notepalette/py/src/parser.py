"""Line tokenizer plus scalar argument parsers for NotePalette."""

CATEGORIES = ("warm", "cool", "pastel", "neutral")
HEX_DIGITS = "0123456789ABCDEF"


def tokenize(line):
    return line.strip().split()


def parse_uint(tok, lo, hi):
    """Parse a plain non-negative decimal token inside [lo, hi]."""
    if tok is None or not tok:
        return None
    idx = 0
    while idx < len(tok):
        ch = tok[idx]
        if ch < "0" or ch > "9":
            return None
        idx += 1
    value = int(tok)
    if value < lo or value > hi:
        return None
    return value


def parse_hex(tok):
    """Return (r, g, b) for a #RRGGBB token, else None."""
    if tok is None or len(tok) != 7 or tok[0] != "#":
        return None
    body = tok[1:].upper()
    i = 0
    while i < 6:
        if body[i] not in HEX_DIGITS:
            return None
        i += 1
    value = int(body, 16)
    r = (value >> 16) & 255
    g = (value >> 8) & 255
    b = value & 255
    return (r, g, b)


def valid_name(tok):
    if tok is None or not tok or len(tok) > 20:
        return False
    for ch in tok:
        if "a" <= ch <= "z" or "A" <= ch <= "Z" or "0" <= ch <= "9":
            continue
        if ch == "_" or ch == "-":
            continue
        return False
    return True


def parse_note(tok):
    """Notes are whitespace-free tokens; '-' denotes the empty note."""
    if tok is None or not tok or len(tok) > 24:
        return None
    if tok == "-":
        return ""
    for ch in tok:
        if ch.isspace():
            return None
    return tok


def parse_category(tok):
    if tok is None:
        return None
    if tok in CATEGORIES:
        return tok
    return None


def arity(toks, low, high):
    return low <= len(toks) - 1 <= high
