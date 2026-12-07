"""Line tokenizer and primitive validators shared by every command."""

CATEGORIES = ("malware", "phishing", "exfil", "lateral", "recon", "c2")

CAT_WEIGHTS = {
    "malware": 50,
    "phishing": 15,
    "exfil": 40,
    "lateral": 25,
    "recon": 10,
    "c2": 35,
}

SCORE_MIN = 0
SCORE_MAX = 1000
TS_MAX = 1000000000
ID_MAX = 1000000000
K_MAX = 100000
WINDOW_MAX = 1000000
MINCOUNT_MAX = 1000
HISTORY_CAP = 64
HOST_MAX = 32
CAT_MAX = 12


def tokenize(line):
    """Split a raw protocol line on arbitrary whitespace."""
    return line.split()


def is_digit_run(text):
    if len(text) == 0:
        return False
    for ch in text:
        if ch < "0" or ch > "9":
            return False
    return True


def parse_int(text, low, high):
    """Parse an optional-sign decimal integer inside [low, high]."""
    body = text
    sign = 1
    if len(body) > 0 and (body[0] == "-" or body[0] == "+"):
        if body[0] == "-":
            sign = -1
        body = body[1:]
    if not is_digit_run(body):
        return None
    if len(body) > 12:
        return None
    value = sign * int(body)
    if value < low or value > high:
        return None
    return value


def is_alpha(ch):
    return ("a" <= ch <= "z") or ("A" <= ch <= "Z")


def is_digit(ch):
    return "0" <= ch <= "9"


def valid_host(text):
    if len(text) == 0 or len(text) > HOST_MAX:
        return False
    for ch in text:
        if is_alpha(ch) or is_digit(ch) or ch == "-" or ch == "_" or ch == ".":
            continue
        return False
    return True


def valid_category(text):
    for cat in CATEGORIES:
        if cat == text:
            return True
    return False


def category_weight(cat):
    """Return the threat weight for a category, 0 when unknown."""
    weight = 0
    for key in CAT_WEIGHTS:
        if key == cat:
            weight = CAT_WEIGHTS[key]
            break
    return weight
