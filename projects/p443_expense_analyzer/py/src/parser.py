"""Tokenizer and integer/field validation helpers."""

ALNUM_EXTRA = "_-"


def tokenize(line):
    """Split a raw protocol line into normalized tokens."""
    parts = []
    buf = ""
    for ch in line:
        if ch in " \t":
            if buf:
                parts.append(buf)
                buf = ""
        else:
            buf += ch
    if buf:
        parts.append(buf)
    return parts


def parse_int(tok):
    """Parse a signed decimal integer strictly; return None on failure."""
    if not tok:
        return None
    i = 0
    sign = 1
    if tok[0] in "+-":
        sign = -1 if tok[0] == "-" else 1
        i = 1
    if i >= len(tok):
        return None
    val = 0
    seen = 0
    while i < len(tok):
        ch = tok[i]
        if ch < "0" or ch > "9":
            return None
        val = val * 10 + (ord(ch) - 48)
        seen += 1
        i += 1
    if seen == 0:
        return None
    return sign * val


def in_range(val, lo, hi):
    """Inclusive range predicate."""
    if val is None:
        return False
    return val >= lo and val <= hi


def valid_category(name):
    """Category names: 1..16 chars from letters, digits, '_' and '-'."""
    if not name:
        return False
    if len(name) > 16:
        return False
    for ch in name:
        if ch.isalnum():
            continue
        if ch in ALNUM_EXTRA:
            continue
        return False
    return True


def parse_amount(tok):
    """Amount must be a positive integer within range."""
    val = parse_int(tok)
    if not in_range(val, 1, 100000000):
        return None
    return val


def parse_day(tok):
    """Day of month must be 1..31."""
    val = parse_int(tok)
    if not in_range(val, 1, 31):
        return None
    return val


def parse_budget(tok):
    """Budget in cents, allowing a zero baseline."""
    val = parse_int(tok)
    if not in_range(val, 0, 100000000):
        return None
    return val


def parse_id(tok):
    """Entity id must be a positive integer within range."""
    val = parse_int(tok)
    if not in_range(val, 1, 100000):
        return None
    return val


def parse_rank_k(tok):
    """Top-K selector, bounded to keep output small."""
    val = parse_int(tok)
    if not in_range(val, 1, 50):
        return None
    return val
