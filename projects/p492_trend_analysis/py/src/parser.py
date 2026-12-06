CATEGORIES = [
    "politics",
    "sports",
    "entertainment",
    "technology",
    "business",
    "health",
    "science",
    "world",
]

ID_MAX = 16
TOPIC_MAX = 24
SCORE_MAX = 100000
SENT_ABS_MAX = 100
VIEWS_MAX = 100000000
VIEW_DELTA_MAX = 1000000
TOP_K_MAX = 100


def tokenize(line):
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def is_digit_char(ch):
    return ch >= "0" and ch <= "9"


def classify_int(tok, lo, hi):
    if tok is None or tok == "":
        return ("bad", 0)
    body = tok
    sign = 1
    if body[0] == "-":
        sign = -1
        body = body[1:]
    elif body[0] == "+":
        return ("bad", 0)
    if body == "":
        return ("bad", 0)
    if len(body) > 12:
        return ("bad", 0)
    for ch in body:
        if not is_digit_char(ch):
            return ("bad", 0)
    value = sign * int(body)
    if value < lo or value > hi:
        return ("range", 0)
    return ("ok", value)


def valid_id(tok):
    if tok is None:
        return False
    n = len(tok)
    if n < 1 or n > ID_MAX:
        return False
    for ch in tok:
        low = "a" <= ch <= "z"
        up = "A" <= ch <= "Z"
        dig = "0" <= ch <= "9"
        if low or up or dig:
            continue
        if ch == "_" or ch == "-":
            continue
        return False
    return True


def valid_topic(tok):
    if tok is None:
        return False
    n = len(tok)
    if n < 1 or n > TOPIC_MAX:
        return False
    for ch in tok:
        code = ord(ch)
        if code < 33 or code > 126:
            return False
    return True


def valid_category(tok):
    return tok is not None and tok in CATEGORIES


def trunc_div(num, den):
    if den == 0:
        return 0
    if num < 0:
        return -((-num) // den)
    return num // den
