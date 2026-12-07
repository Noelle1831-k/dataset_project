"""Tokenizer and primitive argument parsers for the melody engine."""

MAX_ID_LEN = 15
INT_LIMIT = 1000000

DIGITS = "0123456789"
ID_EXTRA = "_-"


def tokenize(line):
    """Split a raw input line on ASCII whitespace, dropping empty tokens."""
    tokens = []
    buf = []
    for ch in line:
        if ch in " \t\r\n\v\f":
            if buf:
                tokens.append("".join(buf))
                buf = []
            continue
        buf.append(ch)
    if buf:
        tokens.append("".join(buf))
    return tokens


def parse_int(tok):
    """Strict signed decimal parse; returns None when malformed or huge."""
    if not tok:
        return None
    sign = 1
    idx = 0
    if tok[0] == "-":
        sign = -1
        idx = 1
    elif tok[0] == "+":
        idx = 1
    body = tok[idx:]
    if not body:
        return None
    for ch in body:
        if ch not in DIGITS:
            return None
    if len(body) > 7:
        return None
    value = 0
    for ch in body:
        value = value * 10 + (ord(ch) - 48)
    if value > INT_LIMIT:
        return None
    return sign * value


def valid_id(tok):
    """Identifiers are 1..15 ASCII alphanumerics, '_' or '-', letter first."""
    if not tok or len(tok) > MAX_ID_LEN:
        return False
    head = tok[0]
    if not (("a" <= head <= "z") or ("A" <= head <= "Z") or head == "_"):
        return False
    for ch in tok:
        low = ch.lower()
        if ("a" <= low <= "z") or ch in DIGITS or ch in ID_EXTRA:
            continue
        return False
    return True


def upper(tok):
    """ASCII-only upper-casing so locale never affects command matching."""
    out = []
    for ch in tok:
        if "a" <= ch <= "z":
            out.append(chr(ord(ch) - 32))
        else:
            out.append(ch)
    return "".join(out)
