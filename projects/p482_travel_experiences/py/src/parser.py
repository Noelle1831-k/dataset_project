CATEGORIES = ("adventure", "culture", "cuisine", "wellness", "nature")
FIELDS = ("name", "category", "locality", "duration", "cost", "seats", "rating")


def tokenize(line):
    return line.strip().split()


def parse_int(tok, lo, hi):
    if not tok:
        return None
    start = 1 if tok[0] in "+-" else 0
    if start >= len(tok):
        return None
    for ch in tok[start:]:
        if ch < "0" or ch > "9":
            return None
    try:
        value = int(tok)
    except ValueError:
        return None
    if value < lo or value > hi:
        return None
    return value


def valid_token(tok, max_len=24):
    if len(tok) < 1 or len(tok) > max_len:
        return False
    for ch in tok:
        if not (ch.isalnum() or ch == "_" or ch == "-"):
            return False
    return True


def valid_category(tok):
    return tok in CATEGORIES


def category_index(tok):
    for i, cat in enumerate(CATEGORIES):
        if cat == tok:
            return i
    return -1


def valid_field(tok):
    return tok in FIELDS


def arity(tokens, count):
    return len(tokens) == count
