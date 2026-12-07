"""Line tokenizer and strict integer parsing helpers."""

INT_MIN = -1000000
INT_MAX = 1000000
MAX_COLS = 12
MAX_ROWS = 200
MAX_SETS = 20
MAX_HISTORY = 150
MAX_UNDO = 100
MAX_ROW_ID = 1000000


def tokenize(line):
    return line.split()


def is_name(tok):
    if tok is None or len(tok) == 0 or len(tok) > 24:
        return False
    first = tok[0]
    if not (first.isalpha() or first == "_"):
        return False
    for ch in tok:
        if not (ch.isalnum() or ch == "_"):
            return False
    return True


def parse_int(tok):
    """Return an int, or None when the token is not a strict decimal integer."""
    if tok is None or len(tok) == 0:
        return None
    body = tok
    if body[0] == "-" or body[0] == "+":
        body = body[1:]
    if len(body) == 0 or len(body) > 9:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    return int(tok)


def parse_value(tok):
    val = parse_int(tok)
    if val is None:
        return None
    if val < INT_MIN or val > INT_MAX:
        return None
    return val


def parse_row_id(tok):
    val = parse_int(tok)
    if val is None or val < 1 or val > MAX_ROW_ID:
        return None
    return val


def parse_col(tok, cols):
    val = parse_int(tok)
    if val is None or val < 1 or val > cols:
        return None
    return val


def parse_count(tok):
    val = parse_int(tok)
    if val is None or val < 1 or val > MAX_UNDO:
        return None
    return val


def arity(args, want):
    return len(args) == want
