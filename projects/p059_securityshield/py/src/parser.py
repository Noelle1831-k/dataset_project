"""Line tokenizer and strict scalar parsers shared by all commands."""

CLASSES = ("cam", "sensor", "gateway", "hub", "lock")
VERDICTS = ("ALLOW", "DENY", "BLOCK")
MAX_IDENT = 31


def tokenize(line):
    """Split a raw input line into whitespace separated tokens."""
    return line.split()


def is_ident(tok):
    if tok is None:
        return False
    if len(tok) == 0 or len(tok) > MAX_IDENT:
        return False
    i = 0
    while i < len(tok):
        ch = tok[i]
        ok = ch.isalnum() or ch == "_" or ch == "-" or ch == "."
        if not ok:
            return False
        i += 1
    return True


def parse_int(tok, lo, hi):
    """Parse an optionally signed decimal integer inside [lo, hi]."""
    if tok is None or len(tok) == 0 or len(tok) > 12:
        return None
    i = 0
    if tok[0] == "-":
        if len(tok) == 1:
            return None
        i = 1
    while i < len(tok):
        ch = tok[i]
        if ch < "0" or ch > "9":
            return None
        i += 1
    value = int(tok)
    if value < lo or value > hi:
        return None
    return value


def is_class(tok):
    return tok in CLASSES


def is_verdict(tok):
    return tok in VERDICTS


def class_base(tok):
    """Base exposure weight for a device class, 0 for unknown classes."""
    if tok == "cam":
        return 40
    if tok == "sensor":
        return 20
    if tok == "gateway":
        return 60
    if tok == "hub":
        return 30
    if tok == "lock":
        return 50
    return 0


def arg_count(tokens, expected):
    """True when the token list carries exactly the expected arity."""
    return len(tokens) == expected
