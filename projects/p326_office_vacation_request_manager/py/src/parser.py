"""Line tokenizer and strict argument validation helpers."""

KINDS = ("ANNUAL", "SICK", "UNPAID")
STATUSES = ("PENDING", "APPROVED", "REJECTED")
EMP_MAX = 24


def tokenize(line):
    """Split a raw protocol line into space separated tokens."""
    return line.split()


def parse_int(tok, lo, hi):
    """Parse a signed base-10 integer inside an inclusive range."""
    if tok is None:
        return None
    body = tok
    if body.startswith("+"):
        body = body[1:]
    if not body:
        return None
    negative = body.startswith("-")
    digits = body[1:] if negative else body
    if not digits.isdigit():
        return None
    try:
        value = int(body)
    except ValueError:
        return None
    if value < lo or value > hi:
        return None
    return value


def valid_emp(tok):
    """Employee handle: 1..24 chars of letters, digits, underscore or dash."""
    if tok is None or len(tok) < 1 or len(tok) > EMP_MAX:
        return False
    for ch in tok:
        if ch.isalnum() or ch == "_" or ch == "-":
            continue
        return False
    return True


def parse_kind(tok):
    """Return the canonical kind name or None when unknown."""
    if tok in KINDS:
        return tok
    return None


def parse_status(tok):
    """Return the canonical status name or None when unknown."""
    if tok in STATUSES:
        return tok
    return None


def parse_filter(tok, allowed):
    """Wildcard filter parser: ALL, ANY or * means no restriction."""
    if tok is None:
        return None
    if tok == "ALL" or tok == "ANY" or tok == "*":
        return None
    for item in allowed:
        if item == tok:
            return item
    return False


def require_count(tokens, expected):
    """Exact token count guard used by the router."""
    return len(tokens) == expected
