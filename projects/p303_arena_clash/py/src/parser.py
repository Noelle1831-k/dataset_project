"""Lexical and numeric helpers shared by the Arena Clash engine."""

INT_MIN = -999999
INT_MAX = 999999
DIGITS = "0123456789"


def tokenize(line):
    cleaned = line.strip()
    if not cleaned:
        return []
    return cleaned.split()


def parse_int(text, low, high):
    """Return (True, value) for a bounded decimal integer, else (False, 0)."""
    if not text:
        return False, 0
    body = text[1:] if text[0] in "+-" else text
    if not body:
        return False, 0
    for ch in body:
        if ch not in DIGITS:
            return False, 0
    value = int(text)
    if value < low or value > high:
        return False, 0
    return True, value


def parse_id(text):
    return parse_int(text, 1, 99999)


def parse_team(text):
    word = text.upper()
    if word == "RED":
        return True, "RED"
    if word == "BLUE":
        return True, "BLUE"
    return False, "-"


def parse_mode(text):
    word = text.upper()
    if word == "TDM" or word == "CTF":
        return True, word
    return False, "-"


def upper_word(text):
    return text.upper()


def err(code):
    return "ERR " + code
