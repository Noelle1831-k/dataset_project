"""Token and scalar parsing helpers for the formatter protocol."""

OPS = ("EQ", "NE", "LT", "LE", "GT", "GE")
NUM_FIELDS = ("id", "score", "active")
STR_FIELDS = ("name", "city")


def split_line(line):
    tokens = line.strip().split()
    if not tokens:
        return "", []
    return tokens[0].upper(), tokens[1:]


def parse_int(text):
    if not text:
        return None
    start = 1 if text[0] in "+-" else 0
    if start == len(text):
        return None
    i = start
    while i < len(text):
        if not ("0" <= text[i] <= "9"):
            return None
        i += 1
    return int(text)


def in_range(value, low, high):
    return value is not None and low <= value <= high


def is_word(text):
    if len(text) < 1 or len(text) > 20:
        return False
    i = 0
    while i < len(text):
        ch = text[i]
        if not (("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9") or ch in "_-"):
            return False
        i += 1
    return True


def parse_id(text):
    value = parse_int(text)
    return value if in_range(value, 1, 1000000) else None


def parse_score(text):
    value = parse_int(text)
    return value if in_range(value, 0, 1000) else None


def parse_active(text):
    value = parse_int(text)
    return value if in_range(value, 0, 1) else None


def parse_pct(text):
    value = parse_int(text)
    return value if in_range(value, 0, 200) else None
