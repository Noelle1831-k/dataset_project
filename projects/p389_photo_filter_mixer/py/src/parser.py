"""Line tokenizer plus strict integer and identifier validation helpers."""

def tokenize(line):
    """Split a raw input line on spaces and tabs, dropping empty tokens."""
    parts = []
    cur = ""
    for ch in line:
        if ch == " " or ch == "\t" or ch == "\r" or ch == "\n":
            if cur:
                parts.append(cur)
                cur = ""
        else:
            cur += ch
    if cur:
        parts.append(cur)
    return parts

def parse_int(tok, lo, hi):
    """Strict decimal parse with explicit sign and inclusive range check."""
    if tok is None or tok == "":
        return None
    body = tok
    neg = False
    if body[0] == "-":
        neg = True
        body = body[1:]
    elif body[0] == "+":
        body = body[1:]
    if body == "":
        return None
    val = 0
    for ch in body:
        if ch < "0" or ch > "9":
            return None
        val = val * 10 + (ord(ch) - 48)
        if val > 4000000000:
            return None
    if neg:
        val = -val
    if val < lo or val > hi:
        return None
    return val

def parse_ident(tok):
    """Identifiers are alphanumeric/underscore/dash, 1..15 chars."""
    if tok is None:
        return None
    if len(tok) == 0 or len(tok) > 15:
        return None
    for ch in tok:
        if ch.isalnum() or ch == "_" or ch == "-":
            continue
        return None
    return tok

def ints(tokens, lo, hi):
    """Parse every token, returning None when any element is invalid."""
    vals = []
    for tok in tokens:
        v = parse_int(tok, lo, hi)
        if v is None:
            return None
        vals.append(v)
    return vals
