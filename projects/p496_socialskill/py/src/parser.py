"""Tokenizing and primitive argument validation for the SocialSkill engine."""

SKILLS = ("COMM", "EMPATHY", "LISTEN", "CONFLICT")
MAX_IDENT = 16


def tokenize(line):
    return line.strip().split()


def is_ident(tok):
    if tok is None or len(tok) == 0 or len(tok) > MAX_IDENT:
        return False
    for ch in tok:
        if ch.isalnum() or ch == "_" or ch == "-":
            continue
        return False
    return True


def parse_int(tok):
    if tok is None or len(tok) == 0:
        return None
    idx = 0
    if tok[0] == "+" or tok[0] == "-":
        idx = 1
    if idx == len(tok):
        return None
    while idx < len(tok):
        ch = tok[idx]
        if ch < "0" or ch > "9":
            return None
        idx += 1
    return int(tok)


def clamp_range(value, low, high):
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def skill_index(tok):
    idx = 0
    for name in SKILLS:
        if name == tok:
            return idx
        idx += 1
    return -1


def skill_name(idx):
    if idx < 0 or idx >= len(SKILLS):
        return "?"
    return SKILLS[idx]


def has_args(args, need):
    return len(args) == need


def upper_cmd(tok):
    if tok is None:
        return ""
    return tok.upper()
