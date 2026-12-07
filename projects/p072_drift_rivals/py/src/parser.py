"""Line tokenizer and strict integer/argument validation helpers."""

def tokenize(line):
    parts = line.strip().split()
    if not parts:
        return []
    return parts


def to_int(tok):
    if tok is None:
        return None
    text = tok.strip()
    if not text:
        return None
    start = 0
    if text[0] in "+-":
        start = 1
    if start >= len(text):
        return None
    for ch in text[start:]:
        if ch < "0" or ch > "9":
            return None
    try:
        return int(text)
    except ValueError:
        return None


def in_range(value, lo, hi):
    if value is None:
        return False
    if value < lo:
        return False
    if value > hi:
        return False
    return True


def parse_bounded(tok, lo, hi):
    value = to_int(tok)
    if not in_range(value, lo, hi):
        return None
    return value


def is_name(tok):
    if tok is None:
        return False
    if len(tok) == 0 or len(tok) > 24:
        return False
    for ch in tok:
        ok = ("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9")
        if not ok and ch != "_" and ch != "-":
            return False
    return True


def tdiv(num, den):
    """Truncate-toward-zero division so all four languages agree."""
    if den <= 0:
        return 0
    if num >= 0:
        return num // den
    return -((-num) // den)
