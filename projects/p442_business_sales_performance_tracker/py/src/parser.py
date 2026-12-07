"""Line tokenizer and scalar validation rules for the sales tracker."""

IDENT_MAX = 24
AMOUNT_MAX = 100000000
UNITS_MAX = 100000
GOAL_MAX = 100000000
MONTH_MIN = 1
MONTH_MAX = 12


def split_tokens(line):
    """Split one protocol line on arbitrary whitespace."""
    return line.strip().split()


def is_ident(tok):
    """Identifiers are short, non-empty runs of letters, digits, '_' or '-'."""
    if tok is None or len(tok) == 0 or len(tok) > IDENT_MAX:
        return False
    for ch in tok:
        if not (ch.isalnum() or ch == "_" or ch == "-"):
            return False
    return True


def parse_int(tok):
    """Return an int for an optionally signed decimal token, else None."""
    if tok is None or len(tok) == 0:
        return None
    body = tok
    if body[0] == "+" or body[0] == "-":
        body = body[1:]
    if len(body) == 0:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    try:
        return int(tok)
    except ValueError:
        return None


def parse_bounded(tok, low, high):
    """Parse an integer and enforce an inclusive domain; None on any failure."""
    val = parse_int(tok)
    if val is None or val < low or val > high:
        return None
    return val


def check_ident(tok):
    """Return (error_code, value) for an identifier field."""
    if not is_ident(tok):
        return ("ERR ARG", None)
    return ("OK", tok)


def check_amount(tok, high=AMOUNT_MAX):
    """Return (error_code, value) for a non-negative money field."""
    val = parse_int(tok)
    if val is None:
        return ("ERR ARG", None)
    if val < 0 or val > high:
        return ("ERR RANGE", None)
    return ("OK", val)


def check_units(tok):
    """Return (error_code, value) for a non-negative unit count."""
    val = parse_int(tok)
    if val is None:
        return ("ERR ARG", None)
    if val < 0 or val > UNITS_MAX:
        return ("ERR RANGE", None)
    return ("OK", val)


def check_month(tok, allow_zero):
    """Validate a month; allow_zero is used by month filters."""
    low = 0 if allow_zero else MONTH_MIN
    val = parse_int(tok)
    if val is None:
        return ("ERR ARG", None)
    if val < low or val > MONTH_MAX:
        return ("ERR RANGE", None)
    return ("OK", val)


def arity(tokens):
    """Number of arguments following the command word."""
    return len(tokens) - 1
