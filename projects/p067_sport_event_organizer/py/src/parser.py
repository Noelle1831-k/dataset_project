import re

TOKEN_RE = re.compile(r"[^ \t\r\n]+")
INT_RE = re.compile(r"-?[0-9]+")
WORD_RE = re.compile(r"[A-Za-z0-9_-]+")
MAX_TOKENS = 8


def parse_line(line):
    if not line:
        return []
    return TOKEN_RE.findall(line)


def parse_int(text):
    if not isinstance(text, str):
        return None
    if INT_RE.fullmatch(text) is None:
        return None
    try:
        return int(text)
    except ValueError:
        return None


def valid_word(text):
    if not isinstance(text, str):
        return False
    return WORD_RE.fullmatch(text) is not None


def in_range(value, low, high):
    if value is None:
        return False
    return low <= value <= high


def error_line(code):
    return "ERR " + code
