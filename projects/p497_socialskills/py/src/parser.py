"""Token level parsing and validation helpers."""

SKILLS = ["communication", "empathy", "listening"]
SKILL_COUNT = 3

UID_MAX = 16
NAME_MAX = 20
NAME_EXTRA = "-_"


def tokenize(line):
    """Split a raw input line into whitespace separated tokens."""
    return line.split()


def is_word_char(ch):
    """ASCII only character class so all four runtimes agree."""
    if "a" <= ch <= "z":
        return True
    if "A" <= ch <= "Z":
        return True
    if "0" <= ch <= "9":
        return True
    return False


def is_uid(tok):
    """Return True when the token is a legal user identifier."""
    if len(tok) < 1 or len(tok) > UID_MAX:
        return False
    for ch in tok:
        if not (is_word_char(ch) or ch == "_"):
            return False
    return True


def is_name(tok):
    """Return True when the token is a legal display name."""
    if len(tok) < 1 or len(tok) > NAME_MAX:
        return False
    for ch in tok:
        if not (is_word_char(ch) or ch in NAME_EXTRA):
            return False
    return True


def skill_index(tok):
    """Map a skill token onto its column index, or -1 when unknown."""
    idx = 0
    while idx < SKILL_COUNT:
        if SKILLS[idx] == tok:
            return idx
        idx += 1
    return -1


def parse_int(tok):
    """Parse an optionally signed decimal integer without any decoration."""
    if tok is None or len(tok) == 0:
        return None
    start = 0
    if tok[0] == "-" or tok[0] == "+":
        start = 1
    if start >= len(tok):
        return None
    digits = 0
    while start + digits < len(tok):
        ch = tok[start + digits]
        if ch < "0" or ch > "9":
            return None
        digits += 1
    if digits == 0:
        return None
    value = int(tok)
    return value


def in_range(value, low, high):
    """Inclusive integer range predicate shared by all commands."""
    if value is None:
        return False
    return value >= low and value <= high
