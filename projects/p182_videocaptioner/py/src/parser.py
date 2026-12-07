"""Line tokenizer and strict argument parsing helpers."""

MAX_TEXT = 60
MAX_NAME = 16
MAX_DURATION = 7200000
MAX_SIZE = 96
MIN_SIZE = 8
INT_LIMIT = 1000000000


def tokenize(line):
    return line.strip().split()


def split_head(line, count):
    parts = line.strip().split(None, count)
    if len(parts) < count:
        return None
    return parts


def parse_int(token):
    if not token:
        return None
    body = token[1:] if token[0] in "+-" else token
    if not body or not body.isdigit():
        return None
    value = int(token)
    if value < -INT_LIMIT or value > INT_LIMIT:
        return None
    return value


def parse_name(token):
    if not token or len(token) > MAX_NAME:
        return None
    for ch in token:
        if not (ch.isalnum() or ch == "_"):
            return None
    return token


def parse_style_token(token):
    if not token or len(token) > MAX_NAME:
        return None
    for ch in token:
        if not (ch.isalnum() or ch in "_-"):
            return None
    return token


def parse_range(start_tok, end_tok, limit):
    start = parse_int(start_tok)
    end = parse_int(end_tok)
    if start is None or end is None:
        return None
    if start < 0 or end <= start or end > limit:
        return None
    return start, end


def parse_duration(token):
    value = parse_int(token)
    if value is None or value <= 0 or value > MAX_DURATION:
        return None
    return value


def clean_text(raw):
    text = " ".join(raw.split())
    if not text or len(text) > MAX_TEXT:
        return None
    return text


def is_blank(line):
    return len(line.strip()) == 0
