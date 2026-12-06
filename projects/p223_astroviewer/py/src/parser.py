"""Line tokenizer and integer argument parsing helpers."""

KINDS = ("star", "planet", "galaxy", "nebula")
MAX_ID = 999999
MAX_OBJECTS = 512


def tokenize(line):
    """Split an input line on whitespace, dropping empty tokens."""
    tokens = []
    buf = []
    for ch in line:
        if ch in " \t\r\n\v\f":
            if buf:
                tokens.append("".join(buf))
                buf = []
        else:
            buf.append(ch)
    if buf:
        tokens.append("".join(buf))
    return tokens


def parse_int(tok):
    """Parse an optionally signed decimal integer. Returns (value, ok)."""
    if tok is None or len(tok) == 0:
        return 0, False
    i = 0
    sign = 1
    if tok[0] == "-":
        sign = -1
        i = 1
    elif tok[0] == "+":
        i = 1
    if i == len(tok):
        return 0, False
    value = 0
    while i < len(tok):
        ch = tok[i]
        if ch < "0" or ch > "9":
            return 0, False
        value = value * 10 + (ord(ch) - 48)
        if value > 4000000000:
            return 0, False
        i += 1
    return sign * value, True


def in_range(value, low, high):
    """Inclusive integer range check."""
    if value < low:
        return False
    if value > high:
        return False
    return True


def is_lower_word(tok, max_len):
    """Validate a token as lowercase ASCII letters/digits only."""
    if tok is None:
        return False
    n = len(tok)
    if n < 1 or n > max_len:
        return False
    for ch in tok:
        if "a" <= ch <= "z":
            continue
        if "0" <= ch <= "9":
            continue
        return False
    return True


def parse_kind(tok):
    """Map a kind token to its canonical lowercase form, or None."""
    if tok is None:
        return None
    low = tok.lower()
    for kind in KINDS:
        if kind == low:
            return kind
    return None


def lower(text):
    """ASCII lowercase copy of a string."""
    out = []
    for ch in text:
        if "A" <= ch <= "Z":
            out.append(chr(ord(ch) + 32))
        else:
            out.append(ch)
    return "".join(out)


def starts_with(text, prefix):
    """True when text begins with prefix (both already lowercase)."""
    if len(prefix) > len(text):
        return False
    i = 0
    while i < len(prefix):
        if text[i] != prefix[i]:
            return False
        i += 1
    return True
