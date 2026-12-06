"""Line tokenizer and strict argument parsers for SchedulePlus."""

MAX_ID_LEN = 12
MAX_TITLE_LEN = 24
MAX_TIME = 1440
MAX_PRIORITY = 5


def tokenize(line):
    return [tok for tok in line.strip().split(" ") if tok != ""]


def is_token(tok, limit):
    if not tok or len(tok) > limit:
        return False
    for ch in tok:
        if not (ch.isalnum() or ch in "_-."):
            return False
    return True


def parse_int(tok):
    if not tok:
        return None
    body = tok
    sign = 1
    if body[0] == "-":
        sign = -1
        body = body[1:]
    elif body[0] == "+":
        body = body[1:]
    if not body:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    return sign * int(body)


def check_priority(value):
    return value >= 1 and value <= MAX_PRIORITY


def check_slot(start, duration):
    if duration < 1:
        return False
    if start < 0 or start >= MAX_TIME:
        return False
    return start + duration <= MAX_TIME


def check_window(start, end):
    return start >= 0 and end <= MAX_TIME and start < end


def check_id(tok):
    return is_token(tok, MAX_ID_LEN)


def check_title(tok):
    return is_token(tok, MAX_TITLE_LEN)
