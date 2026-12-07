import re

LANGS = ("py", "js", "cpp", "c")
ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"
INT_PATTERN = re.compile(r"[+-]?\d+")


def tokenize(line):
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def parse_int(text, low, high):
    if text is None or INT_PATTERN.fullmatch(text) is None:
        return None
    value = int(text)
    if value < low or value > high:
        return None
    return value


def valid_id(text):
    if text is None or len(text) == 0 or len(text) > 32:
        return False
    for ch in text:
        if ch not in ID_CHARS:
            return False
    return True


def parse_lang(text):
    if text is None:
        return None
    lower = text.lower()
    if lower not in LANGS:
        return None
    return lower


def parse_lang_filter(text):
    if text == "*":
        return "*"
    return parse_lang(text)


def parse_tail(args, count):
    if len(args) != count:
        return None
    return args
