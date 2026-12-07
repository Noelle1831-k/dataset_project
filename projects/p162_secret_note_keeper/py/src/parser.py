"""Token scanning and lexical validation helpers."""

MAX_ID = 12
MAX_BODY = 64
MIN_PRIO = 1
MAX_PRIO = 5
MAX_RANK = 100
MAX_TOKENS = 8


def split_tokens(line):
    """Split a raw stdin line into whitespace separated tokens."""
    tokens = line.strip().split()
    if len(tokens) > MAX_TOKENS:
        return None
    return tokens


def is_printable(ch):
    return 32 <= ord(ch) <= 126


def valid_id(tok):
    """Identifiers are 1..12 alphanumerics or underscores."""
    if tok is None:
        return False
    if len(tok) == 0 or len(tok) > MAX_ID:
        return False
    for ch in tok:
        if "a" <= ch <= "z":
            continue
        if "A" <= ch <= "Z":
            continue
        if "0" <= ch <= "9":
            continue
        if ch == "_":
            continue
        return False
    return True


def valid_text(tok):
    """Note bodies and search tokens are 1..64 printable ASCII characters."""
    if tok is None:
        return False
    if len(tok) == 0 or len(tok) > MAX_BODY:
        return False
    for ch in tok:
        if not is_printable(ch) or ch == " ":
            return False
    return True


def parse_int(tok, lo, hi):
    """Parse an optional-sign decimal token into a bounded integer."""
    if tok is None or len(tok) == 0:
        return None
    start = 0
    negative = False
    if tok[0] == "-":
        negative = True
        start = 1
    elif tok[0] == "+":
        start = 1
    if start >= len(tok):
        return None
    i = start
    digits = 0
    while i < len(tok):
        ch = tok[i]
        if not ("0" <= ch <= "9"):
            return None
        digits += 1
        i += 1
    if digits > 9:
        return None
    value = int(tok[start:])
    if negative:
        value = -value
    if value < lo or value > hi:
        return None
    return value


def parse_prio(tok):
    return parse_int(tok, MIN_PRIO, MAX_PRIO)


def parse_rank(tok):
    return parse_int(tok, 1, MAX_RANK)


def lower_ascii(text):
    """ASCII-only lowercasing keeps every language byte identical."""
    out = []
    for ch in text:
        if "A" <= ch <= "Z":
            out.append(chr(ord(ch) + 32))
        else:
            out.append(ch)
    return "".join(out)


def contains(haystack, needle):
    """Substring scan used by FIND, implemented without locale folding."""
    h = lower_ascii(haystack)
    n = lower_ascii(needle)
    if len(n) == 0:
        return True
    if len(n) > len(h):
        return False
    limit = len(h) - len(n) + 1
    i = 0
    while i < limit:
        if h[i:i + len(n)] == n:
            return True
        i += 1
    return False
