"""Line tokenizer plus primitive integer, style and color parsing."""

STYLES = ("grid", "dots", "stripes", "checker", "weave")
STYLE_CODES = {"grid": 1, "dots": 2, "stripes": 3, "checker": 4, "weave": 5}
MOD = 1000000007


def tokenize(line):
    """Split a protocol line into whitespace separated tokens."""
    return line.split()


def parse_int(tok):
    """Strict signed decimal parser; None means malformed."""
    if tok is None or tok == "":
        return None
    text = tok
    sign = 1
    if text[0] == "-":
        sign = -1
        text = text[1:]
    elif text[0] == "+":
        text = text[1:]
    if text == "":
        return None
    value = 0
    for ch in text:
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > 100000000:
            return None
    return value * sign


def parse_style(tok):
    """Map a style name to its stable 1-based code, -1 when unknown."""
    if tok in STYLE_CODES:
        return STYLE_CODES[tok]
    return -1


def parse_color(tok):
    """Validate a color token and hash it into the digest domain."""
    if tok is None or len(tok) < 1 or len(tok) > 16:
        return None
    for ch in tok:
        letter = (ch >= "a" and ch <= "z") or (ch >= "A" and ch <= "Z")
        digit = ch >= "0" and ch <= "9"
        if not letter and not digit and ch != "#":
            return None
    return hash_token(tok)


def hash_token(tok):
    """Polynomial string hash shared by all four implementations."""
    h = 0
    for ch in tok:
        h = (h * 131 + ord(ch)) % MOD
    return h


def in_range(value, low, high):
    """Inclusive range predicate used by every validating command."""
    return value is not None and value >= low and value <= high
