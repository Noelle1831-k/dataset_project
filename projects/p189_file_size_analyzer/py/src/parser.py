"""Line tokenizer, integer parsing and token validation helpers."""

MAX_ID_LEN = 16
MAX_PATH_LEN = 200
MAX_SIZE = 10 ** 12
MAX_COUNT = 10 ** 9


def is_digit(ch):
    return "0" <= ch <= "9"


def is_alpha(ch):
    return ("a" <= ch <= "z") or ("A" <= ch <= "Z")


def is_alnum(ch):
    return is_digit(ch) or is_alpha(ch)


def tokenize(line):
    parts = []
    current = ""
    started = False
    for ch in line:
        if ch in " \t\r\n":
            if started:
                parts.append(current)
                current = ""
                started = False
        else:
            current += ch
            started = True
    if started:
        parts.append(current)
    return parts


def parse_int(text):
    if not text:
        return None
    start = 0
    if text[0] == "-":
        start = 1
    if start >= len(text):
        return None
    for i in range(start, len(text)):
        if not is_digit(text[i]):
            return None
    return int(text)


def parse_size(text):
    value = parse_int(text)
    if value is None or value < 0 or value > MAX_SIZE:
        return None
    return value


def parse_count(text):
    value = parse_int(text)
    if value is None or value < 0 or value > MAX_COUNT:
        return None
    return value


def valid_id(text):
    if len(text) == 0 or len(text) > MAX_ID_LEN:
        return False
    for ch in text:
        if not (is_alnum(ch) or ch in "_.-"):
            return False
    return True


def valid_path(text):
    if len(text) == 0 or len(text) > MAX_PATH_LEN:
        return False
    if text == "/":
        return False
    for ch in text:
        if not (is_alnum(ch) or ch in "._/-"):
            return False
    return True


def ext_of(path):
    slash = path.rfind("/")
    base = path[slash + 1:] if slash >= 0 else path
    dot = base.rfind(".")
    if dot <= 0:
        return "(none)"
    raw = base[dot + 1:]
    if not raw:
        return "(none)"
    out = ""
    for ch in raw:
        if "A" <= ch <= "Z":
            out += chr(ord(ch) + 32)
        else:
            out += ch
    return out
