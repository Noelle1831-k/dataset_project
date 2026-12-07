"""Line tokenizer and safe integer / identifier validation helpers."""

AMP_MIN = -10000
AMP_MAX = 10000
STYLES = ("neon", "mono", "magma", "ice")
MAX_DIGITS = 9


def tokenize(line):
    """Split a raw stdin line into whitespace separated tokens."""
    return line.strip().split()


def parse_int(tok):
    """Parse an optionally signed decimal integer, or return None."""
    if tok is None or tok == "":
        return None
    start = 1 if tok[0] in "+-" else 0
    if start >= len(tok) or len(tok) - start > MAX_DIGITS:
        return None
    for ch in tok[start:]:
        if ch < "0" or ch > "9":
            return None
    return int(tok)


def in_range(value, low, high):
    """True when value is a parsed integer inside the inclusive bounds."""
    return value is not None and low <= value <= high


def is_digit(ch):
    return "0" <= ch <= "9"


def valid_id(tok):
    """Identifiers are 1..15 ASCII alphanumerics or underscores."""
    if len(tok) < 1 or len(tok) > 15:
        return False
    for ch in tok:
        ok = ("a" <= ch <= "z") or ("A" <= ch <= "Z") or is_digit(ch) or ch == "_"
        if not ok:
            return False
    return True


def valid_title(tok):
    return 1 <= len(tok) <= 31


def valid_style(tok):
    return tok in STYLES


def trunc_div(num, den):
    """Integer division truncated toward zero (portable across languages)."""
    if den == 0:
        return 0
    if num < 0:
        return -((-num) // den)
    return num // den


def isqrt(num):
    """Exact floor square root using a bounded binary search."""
    if num <= 0:
        return 0
    low = 0
    high = 1
    while high * high <= num:
        high *= 2
    while low + 1 < high:
        mid = (low + high) // 2
        if mid * mid <= num:
            low = mid
        else:
            high = mid
    return low
