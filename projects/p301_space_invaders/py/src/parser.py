"""Line tokenizer and integer/argument validation helpers."""

ALPHA = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_"


def tokenize(line):
    """Split a raw input line into whitespace separated tokens."""
    parts = []
    cur = []
    for ch in line:
        if ch == " " or ch == "\t" or ch == "\r" or ch == "\n":
            if cur:
                parts.append("".join(cur))
                cur = []
        else:
            cur.append(ch)
    if cur:
        parts.append("".join(cur))
    return parts


def is_int(tok):
    """True when tok is an optionally signed decimal integer literal."""
    if not tok:
        return False
    body = tok[1:] if tok[0] in "+-" else tok
    if not body:
        return False
    if len(body) > 9:
        return False
    for ch in body:
        if ch < "0" or ch > "9":
            return False
    return True


def parse_int(tok):
    """Convert a validated token to int, sign handled explicitly."""
    if tok[0] == "-":
        return -int(tok[1:])
    if tok[0] == "+":
        return int(tok[1:])
    return int(tok)


def parse_int_arg(tokens, idx, lo, hi):
    """Return (value, ok) for a bounded integer argument."""
    if idx >= len(tokens):
        return 0, False
    tok = tokens[idx]
    if not is_int(tok):
        return 0, False
    val = parse_int(tok)
    if val < lo or val > hi:
        return 0, False
    return val, True


def valid_id(tok):
    """Entity identifiers are compact and alphanumeric with underscore."""
    if not tok or len(tok) > 24:
        return False
    for ch in tok:
        if ch not in ALPHA:
            return False
    return True


def valid_kind(tok):
    """Only the four fleet kinds are recognised."""
    if tok == "player":
        return True
    if tok == "alien":
        return True
    if tok == "boss":
        return True
    return tok == "powerup"


def exact_len(tokens, n):
    """Arity guard shared by the dispatcher."""
    return len(tokens) == n
