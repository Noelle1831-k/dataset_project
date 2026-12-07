"""Tokenizer and field validation helpers for the TaskArranger protocol."""

CATEGORIES = ("WORK", "PERSONAL", "STUDY", "HOME")
DAY_MINUTES = 1440
MAX_ID = 16
MAX_TITLE = 24
MAX_PRIO = 5
MAX_DUR = 480
SLOT_STEP = 5


def tokenize(line):
    return line.split()


def is_alpha(ch):
    return ("a" <= ch <= "z") or ("A" <= ch <= "Z")


def is_digit(ch):
    return "0" <= ch <= "9"


def parse_int(token):
    """Strict base-10 parser: optional '-' followed by at least one digit."""
    if not token:
        return None
    body = token
    sign = 1
    if body[0] == "-":
        sign = -1
        body = body[1:]
    if not body or len(body) > 7:
        return None
    value = 0
    for ch in body:
        if not is_digit(ch):
            return None
        value = value * 10 + (ord(ch) - 48)
    return sign * value


def valid_id(text):
    if not text or len(text) > MAX_ID:
        return False
    for ch in text:
        if is_alpha(ch) or is_digit(ch) or ch == "_":
            continue
        return False
    return True


def valid_title(text):
    if not text or len(text) > MAX_TITLE:
        return False
    for ch in text:
        if is_alpha(ch) or is_digit(ch) or ch == "_" or ch == "-":
            continue
        return False
    return True


def valid_category(text):
    return text in CATEGORIES


def valid_priority(value):
    return value is not None and 1 <= value <= MAX_PRIO


def valid_duration(value):
    if value is None:
        return False
    if value < SLOT_STEP or value > MAX_DUR:
        return False
    return value % SLOT_STEP == 0


def valid_start(value):
    if value is None:
        return False
    if value == -1:
        return True
    if value < 0 or value > DAY_MINUTES:
        return False
    return value % SLOT_STEP == 0


def valid_span(start, duration):
    if start == -1:
        return True
    return start + duration <= DAY_MINUTES
