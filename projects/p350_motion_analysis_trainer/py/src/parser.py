"""Line tokenizer plus strict integer and domain validation helpers."""

MAX_ID = 100000
MAX_SCORE = 1000
MAX_FRAMES = 100000
MAX_RECORDS = 128
MAX_BUDGET = 1000
HISTORY_CAP = 64
OUTLIER_DELTA = 200
SPORTS = ("run", "swim", "jump", "lift")


def tokenize(line):
    return line.strip().split()


def parse_int(tok):
    """Strict base-10 parser: optional single '-' sign, digits only."""
    if not tok:
        return False, 0
    body = tok
    sign = 1
    if body[0] == "-":
        sign = -1
        body = body[1:]
    if not body:
        return False, 0
    value = 0
    for ch in body:
        if ch < "0" or ch > "9":
            return False, 0
        value = value * 10 + (ord(ch) - 48)
        if value > 1000000000:
            return False, 0
    return True, sign * value


def parse_id(tok):
    ok, value = parse_int(tok)
    if not ok:
        return "SYNTAX", 0
    if value < 1 or value > MAX_ID:
        return "ID_RANGE", 0
    return "", value


def parse_score(tok):
    ok, value = parse_int(tok)
    if not ok:
        return "SYNTAX", 0
    if value < 0 or value > MAX_SCORE:
        return "RANGE", 0
    return "", value


def parse_frames(tok):
    ok, value = parse_int(tok)
    if not ok:
        return "SYNTAX", 0
    if value < 0 or value > MAX_FRAMES:
        return "RANGE", 0
    return "", value


def parse_sport(tok):
    for name in SPORTS:
        if name == tok:
            return "", tok
    return "SPORT", ""


def parse_budget(tok):
    ok, value = parse_int(tok)
    if not ok:
        return "SYNTAX", 0
    if value < 0 or value > MAX_BUDGET:
        return "RANGE", 0
    return "", value


def valid_athlete(tok):
    if not tok or len(tok) > 32:
        return False
    for ch in tok:
        if ch.isascii() and (ch.isalnum() or ch == "_"):
            continue
        return False
    return True
