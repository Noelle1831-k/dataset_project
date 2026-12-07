"""Line tokenizer and strict scalar parsers for the VideoHighlighter engine."""

MAX_MS = 3600000
MAX_SCORE = 1000
MAX_CLIPS_LIMIT = 100
MAX_ID_LEN = 16
ID_EXTRA = ("_", "-")


def tokenize(line):
    text = line.strip()
    if not text:
        return []
    return text.split()


def is_digit_run(tok):
    if not tok:
        return False
    for ch in tok:
        if ch < "0" or ch > "9":
            return False
    return True


def parse_int(tok):
    if tok is None:
        return None
    body = tok
    sign = 1
    if body.startswith("-"):
        sign = -1
        body = body[1:]
    if not is_digit_run(body):
        return None
    if len(body) > 12:
        return None
    value = 0
    for ch in body:
        value = value * 10 + (ord(ch) - 48)
    return sign * value


def valid_id(tok):
    if not tok or len(tok) > MAX_ID_LEN:
        return False
    for ch in tok:
        if "a" <= ch <= "z" or "A" <= ch <= "Z" or "0" <= ch <= "9":
            continue
        if ch in ID_EXTRA:
            continue
        return False
    return True


def classify_int(tok, lo, hi):
    value = parse_int(tok)
    if value is None:
        return "TYPE", 0
    if value < lo or value > hi:
        return "RANGE", value
    return "OK", value
