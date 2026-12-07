"""Line tokenizer, integer parsing and shared domain constants."""

CLASSES = ("local", "arterial", "highway", "express")
FREE_SPEED = {"local": 40, "arterial": 55, "highway": 90, "express": 110}
BASE_RISK = {"local": 3000, "arterial": 3600, "highway": 3200, "express": 2800}

MAX_ID = 1000000
MAX_SEGMENTS = 256
MAX_LANES = 8
MAX_HOUR = 23
MAX_NAME = 31
MAX_OBS_PER_SEG = 24
MAX_HISTORY = 256
INT_LIMIT = 1000000000

COMMANDS = ("ADD", "OBS", "DEL", "PREDICT", "RANK", "QUERY", "STATS", "UNDO")
ARITY = {"ADD": 5, "OBS": 5, "DEL": 1, "PREDICT": 2, "RANK": 1,
         "QUERY": 3, "STATS": 1, "UNDO": 0}

ARG = "ARG"
TYPE = "TYPE"
RANGE = "RANGE"
DUP = "DUP"
FULL = "FULL"
NOTFOUND = "NOTFOUND"
EMPTY = "EMPTY"
CMDERR = "CMD"


def split_line(line):
    return [tok for tok in line.split() if tok]


def is_blank(line):
    return len(line.strip()) == 0


def parse_int(token):
    if token is None or len(token) == 0:
        return None
    index = 0
    sign = 1
    if token[0] == "-":
        sign = -1
        index = 1
    elif token[0] == "+":
        index = 1
    if index >= len(token):
        return None
    value = 0
    while index < len(token):
        ch = token[index]
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > INT_LIMIT:
            return None
        index += 1
    return sign * value


def in_range(value, low, high):
    if value is None:
        return False
    return value >= low and value <= high


def parse_hour(token):
    value = parse_int(token)
    if in_range(value, 0, MAX_HOUR):
        return value
    return None


def parse_class(token):
    if token in FREE_SPEED:
        return token
    return None


def valid_name(token):
    if token is None or len(token) == 0 or len(token) > MAX_NAME:
        return False
    for ch in token:
        if ch.isalpha() and ch.isascii():
            continue
        if ch >= "0" and ch <= "9":
            continue
        if ch == "_" or ch == "-":
            continue
        return False
    return True


def parse_bounded(token, low, high):
    value = parse_int(token)
    if value is None:
        return None, "ERR TYPE"
    if not in_range(value, low, high):
        return None, "ERR RANGE"
    return value, None


def known_command(word):
    return word in ARITY


def arity(word):
    return ARITY.get(word, -1)


def check_arity(word, tokens):
    need = arity(word)
    if need < 0:
        return False
    return len(tokens) - 1 == need
