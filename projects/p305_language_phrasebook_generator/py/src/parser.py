"""Tokenization and strict ASCII field validation for the phrasebook CLI."""

CATEGORIES = ["greeting", "dining", "transport", "shopping", "emergency", "custom"]
GOALS = ["travel", "fluency", "business", "exam"]
FIELDS = ["cat", "level", "mastery", "text"]
MAX_TEXT = 32
MAX_IDENT = 24


def is_digit(ch):
    return "0" <= ch <= "9"


def is_alpha(ch):
    return ("a" <= ch <= "z") or ("A" <= ch <= "Z")


def is_ident(tok):
    if len(tok) == 0 or len(tok) > MAX_IDENT:
        return False
    if not is_alpha(tok[0]) and not is_digit(tok[0]):
        return False
    for ch in tok[1:]:
        if is_alpha(ch) or is_digit(ch) or ch == "_" or ch == "-":
            continue
        return False
    return True


def is_text(tok):
    if len(tok) == 0 or len(tok) > MAX_TEXT:
        return False
    for ch in tok:
        if is_alpha(ch) or is_digit(ch) or ch == "_":
            continue
        return False
    return True


def parse_int(tok):
    if len(tok) == 0:
        return None
    start = 0
    if tok[0] == "+" or tok[0] == "-":
        start = 1
    if start == len(tok):
        return None
    cursor = start
    while cursor < len(tok):
        if not is_digit(tok[cursor]):
            return None
        cursor += 1
    value = int(tok)
    if value < -2147483648 or value > 2147483647:
        return None
    return value


def parse_category(tok):
    index = 0
    while index < len(CATEGORIES):
        if CATEGORIES[index] == tok:
            return CATEGORIES[index]
        index += 1
    return None


def parse_goal(tok):
    index = 0
    while index < len(GOALS):
        if GOALS[index] == tok:
            return GOALS[index]
        index += 1
    return None


def parse_level(tok):
    value = parse_int(tok)
    if value is None:
        return None
    if value < 1 or value > 5:
        return None
    return value


def parse_mastery(tok):
    value = parse_int(tok)
    if value is None:
        return None
    if value < 0 or value > 100:
        return None
    return value


def parse_field(tok):
    index = 0
    while index < len(FIELDS):
        if FIELDS[index] == tok:
            return FIELDS[index]
        index += 1
    return None


def tokenize(line):
    return line.split()
