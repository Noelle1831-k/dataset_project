"""Line tokenizer and argument validation helpers (Python reference)."""


def tokenize(line):
    """Split a raw input line on runs of spaces and tabs."""
    out = []
    cur = ""
    for ch in line:
        if ch == " " or ch == "\t" or ch == "\r" or ch == "\n":
            if cur != "":
                out.append(cur)
                cur = ""
        else:
            cur += ch
    if cur != "":
        out.append(cur)
    return out


def parse_int(tok):
    """Strict signed base-10 parse; None when the token is not an integer."""
    if tok is None:
        return None
    body = tok
    if body[:1] == "+" or body[:1] == "-":
        body = body[1:]
    if body == "":
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    return int(tok)


def parse_nonneg(tok):
    """Parse a non-negative integer token or None."""
    val = parse_int(tok)
    if val is None:
        return None
    if val < 0:
        return None
    return val


def parse_range(tok, lo, hi):
    """Parse a token bounded by [lo, hi] inclusive or None."""
    val = parse_int(tok)
    if val is None:
        return None
    if val < lo or val > hi:
        return None
    return val


def valid_name(tok):
    """Names are lowercase ascii letters, digits and underscores, 1..24 chars."""
    if tok is None:
        return False
    if len(tok) < 1 or len(tok) > 24:
        return False
    for ch in tok:
        if "a" <= ch <= "z":
            continue
        if ch == "_":
            continue
        if "0" <= ch <= "9":
            continue
        return False
    return True


def comma_split(line):
    """Token scan for free-text fields separated by commas (used by QUERY)."""
    parts = []
    acc = ""
    i = 0
    while i < len(line):
        ch = line[i]
        if ch == ",":
            parts.append(acc)
            acc = ""
        else:
            acc += ch
        i += 1
    parts.append(acc)
    return parts
