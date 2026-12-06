"""Tokenizing, integer parsing and domain validation helpers."""

THEMES = {"forest": 3, "ocean": 4, "space": 5, "castle": 6, "city": 2}
CHARACTERS = {"fox": 2, "bear": 3, "robot": 4, "fairy": 5, "dragon": 6}
MAX_SCENES = 12


def tokenize(line):
    text = line.strip()
    if not text:
        return []
    return text.split()


def parse_int(tok, lo, hi):
    if tok is None or tok == "":
        return None
    start = 0
    if tok[0] == "-":
        start = 1
    elif tok[0] == "+":
        return None
    if start >= len(tok):
        return None
    for ch in tok[start:]:
        if ch < "0" or ch > "9":
            return None
    value = int(tok)
    if value < lo or value > hi:
        return None
    return value


def valid_id(tok):
    if not tok or len(tok) > 12:
        return False
    if not ("a" <= tok[0] <= "z"):
        return False
    for ch in tok:
        ok = ("a" <= ch <= "z") or ("0" <= ch <= "9") or ch == "_"
        if not ok:
            return False
    return True


def valid_title(tok):
    if not tok or len(tok) > 24:
        return False
    for ch in tok:
        ok = ("a" <= ch <= "z") or ("0" <= ch <= "9") or ch == "_" or ch == "-"
        if not ok:
            return False
    return True


def valid_theme(tok):
    return tok is not None and tok in THEMES


def valid_character(tok):
    return tok is not None and tok in CHARACTERS


def arity(args, count):
    return len(args) == count
