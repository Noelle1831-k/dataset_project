"""Token and numeric validation helpers for the NoteHub protocol."""

LANGS = ("py", "js", "cpp", "c", "java", "go", "rust", "ts")
MAX_ID = 32
MAX_TITLE = 64
MAX_LINES = 1000000


def is_token(text):
    if not text or len(text) > MAX_TITLE:
        return False
    for ch in text:
        code = ord(ch)
        digit = 48 <= code <= 57
        upper = 65 <= code <= 90
        lower = 97 <= code <= 122
        if not (digit or upper or lower or ch == "_" or ch == "-"):
            return False
    return True


def parse_int(text, low, high):
    """Return (value, error_code); strict decimal syntax with optional sign."""
    if not text:
        return None, "VALUE"
    pos = 0
    if text[0] == "-":
        pos = 1
    if text[0] == "+":
        pos = 1
    if pos == len(text):
        return None, "VALUE"
    while pos < len(text):
        ch = text[pos]
        if ch < "0" or ch > "9":
            return None, "VALUE"
        pos += 1
    value = int(text)
    if value < low or value > high:
        return None, "VALUE"
    return value, None


def parse_lang(text, wildcard):
    if wildcard and text == "*":
        return text, None
    if text not in LANGS:
        return None, "VALUE"
    return text, None


def split_line(line):
    parts = line.split()
    if not parts:
        return None
    return parts


def command_name(parts):
    if parts is None:
        return None
    return parts[0].upper()
