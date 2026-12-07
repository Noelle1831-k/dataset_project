"""Tokenisation plus strict integer and identifier validation."""

MAX_ID_LEN = 24
MAX_AGENT_LEN = 16
MAX_SUBJECT_LEN = 40
STATES = ("OPEN", "PENDING", "RESOLVED", "CLOSED")


def tokenize(line):
    return line.strip().split()


def parse_int(text, low, high):
    if text is None:
        return None
    body = text
    if body.startswith("-"):
        body = body[1:]
    if not body:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = int(text)
    if value < low or value > high:
        return None
    return value


def valid_code(text, max_len):
    if text is None:
        return False
    if len(text) < 1 or len(text) > max_len:
        return False
    for ch in text:
        low = "a" <= ch <= "z"
        up = "A" <= ch <= "Z"
        digit = "0" <= ch <= "9"
        if not (low or up or digit or ch == "_" or ch == "-"):
            return False
    return True


def valid_state(text):
    return text in STATES


def parse_priority(text):
    return parse_int(text, 1, 5)


def parse_minutes(text):
    return parse_int(text, 0, 1000000)


def parse_k(text):
    return parse_int(text, 1, 100)


def make_subject(words):
    if not words:
        return "-"
    joined = "_".join(words)
    if len(joined) > MAX_SUBJECT_LEN:
        joined = joined[:MAX_SUBJECT_LEN]
    return joined
