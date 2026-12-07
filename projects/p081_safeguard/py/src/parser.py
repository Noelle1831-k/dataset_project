"""Token and scalar parsing helpers for the SafeGuard protocol."""


def tokenize(line):
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def _is_digit(ch):
    return "0" <= ch <= "9"


def is_id(value):
    if not value or len(value) > 16:
        return False
    first = value[0]
    if not (_is_digit(first) or ("A" <= first <= "Z") or ("a" <= first <= "z")):
        return False
    for ch in value[1:]:
        if _is_digit(ch) or ("A" <= ch <= "Z") or ("a" <= ch <= "z"):
            continue
        if ch == "_" or ch == "-":
            continue
        return False
    return True


def parse_int(text, allow_negative=False):
    if not text:
        return None
    start = 0
    if text[0] == "-":
        if not allow_negative:
            return None
        start = 1
    if start >= len(text):
        return None
    for index in range(start, len(text)):
        if not _is_digit(text[index]):
            return None
    try:
        return int(text)
    except ValueError:
        return None


def parse_ranged(text, low, high, allow_negative=False):
    value = parse_int(text, allow_negative)
    if value is None or value < low or value > high:
        return None
    return value
