"""Tokenizing and integer parsing helpers for the layout engine."""

MAXINT = 1 << 40


def tokenize(line):
    """Split a raw stdin line into a list of whitespace-free tokens."""
    stripped = line.strip()
    if not stripped:
        return []
    out = []
    for piece in stripped.split(" "):
        if piece != "":
            out.append(piece)
    return out


def parse_int(tok):
    """Parse a decimal integer token; return None when it is malformed."""
    if tok is None or tok == "":
        return None
    body = tok
    sign = 1
    if body[0] == "-":
        sign = -1
        body = body[1:]
    elif body[0] == "+":
        body = body[1:]
    if body == "":
        return None
    value = 0
    for ch in body:
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > MAXINT:
            return None
    return sign * value


def parse_args(tokens, lo, hi):
    """Parse tokens[lo:hi] as integers; None if any fails."""
    out = []
    idx = lo
    while idx < hi:
        val = parse_int(tokens[idx])
        if val is None:
            return None
        out.append(val)
        idx += 1
    return out


def in_range(value, lo, hi):
    """Closed-interval membership used by all range validators."""
    return value >= lo and value <= hi


def parse_id(tok):
    """Identifiers are alphanumerics plus underscore, length 1..24."""
    if tok is None:
        return None
    if len(tok) < 1 or len(tok) > 24:
        return None
    for ch in tok:
        ok = ("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9") or ch == "_"
        if not ok:
            return None
    return tok


def arity_ok(tokens, count):
    """A command needs exactly count following arguments."""
    return len(tokens) == count + 1


def validate_box(x, y, w, h, cw, ch):
    """Outcome string for a rectangle against the canvas rectangle."""
    if w < 1 or h < 1:
        return "RANGE"
    if x < 0 or y < 0:
        return "BOUNDS"
    if x + w > cw or y + h > ch:
        return "BOUNDS"
    return "OK"
