"""Line tokenizer and strictly integer argument parsing for QuickBite Plus."""

MAX_TOKEN_LEN = 24
LETTERS = "abcdefghijklmnopqrstuvwxyz"
UPPER = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
DIGITS = "0123456789"
EXTRA = "_-"


def tokenize(line):
    """Split a raw stdin line into whitespace separated tokens."""
    return line.strip().split()


def valid_token(tok):
    """Identifiers, names and cuisines share one conservative alphabet."""
    if tok is None:
        return False
    size = len(tok)
    if size < 1 or size > MAX_TOKEN_LEN:
        return False
    for ch in tok:
        if ch not in LETTERS and ch not in UPPER and ch not in DIGITS and ch not in EXTRA:
            return False
    return True


def read_int(tok):
    """Parse a base-10 integer token, returning None when it is not one."""
    if tok is None or len(tok) == 0:
        return None
    start = 0
    if tok[0] == "-":
        if len(tok) == 1:
            return None
        start = 1
    for idx in range(start, len(tok)):
        if tok[idx] not in DIGITS:
            return None
    value = int(tok)
    return value


def check_int(tok, low, high):
    """Return (error, value); error is None only when the window is respected."""
    value = read_int(tok)
    if value is None:
        return ("BAD_NUM", 0)
    if value < low or value > high:
        return ("RANGE", 0)
    return (None, value)


def check_mode(tok):
    """Only the two fulfilment modes are legal."""
    if tok == "PICKUP":
        return "PICKUP"
    if tok == "DELIVERY":
        return "DELIVERY"
    return None


def arity(tokens, low, high):
    """Token count guard; the command word counts as the first token."""
    size = len(tokens)
    if size < low:
        return False
    if high >= 0 and size > high:
        return False
    return True
