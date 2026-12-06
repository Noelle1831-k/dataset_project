"""Tokenizer, scalar validators and per-command argument parsers."""

TIERS = ("A", "B", "C")
FIELDS = ("name", "tier", "score", "spend")
MAX_NAME = 32
MAX_SCORE = 1000
MAX_SPEND = 100000000
MAX_DELTA = 500
MAX_ID = 1000000000

ERR_SYNTAX = "ERR SYNTAX"
ERR_ARG = "ERR ARG"
ERR_RANGE = "ERR RANGE"


def tokenize(line):
    return line.split()


def parse_int(text):
    if text is None or len(text) == 0:
        return None
    start = 0
    if text[0] == "+" or text[0] == "-":
        start = 1
        if len(text) == 1:
            return None
    index = start
    while index < len(text):
        ch = text[index]
        if ch < "0" or ch > "9":
            return None
        index += 1
    return int(text)


def parse_uint(text):
    value = parse_int(text)
    if value is None or value < 0:
        return None
    return value


def is_alpha(ch):
    return ("a" <= ch <= "z") or ("A" <= ch <= "Z")


def is_digit(ch):
    return "0" <= ch <= "9"


def valid_name(text):
    if text is None or len(text) == 0 or len(text) > MAX_NAME:
        return False
    for ch in text:
        if is_alpha(ch) or is_digit(ch):
            continue
        if ch == "_" or ch == "-":
            continue
        return False
    return True


def valid_tier(text):
    return text in TIERS


def valid_field(text):
    return text in FIELDS


def in_range(value, low, high):
    return value is not None and value >= low and value <= high


def parse_id(text):
    vid = parse_uint(text)
    if vid is None:
        return (ERR_ARG, None)
    if not in_range(vid, 1, MAX_ID):
        return (ERR_RANGE, None)
    return (None, vid)


def parse_add(tokens):
    if len(tokens) != 6:
        return (ERR_SYNTAX, None)
    vid = parse_uint(tokens[1])
    score = parse_uint(tokens[4])
    spend = parse_uint(tokens[5])
    name = tokens[2]
    tier = tokens[3]
    if vid is None or score is None or spend is None:
        return (ERR_ARG, None)
    if not valid_name(name) or not valid_tier(tier):
        return (ERR_ARG, None)
    if not in_range(vid, 1, MAX_ID):
        return (ERR_RANGE, None)
    if not in_range(score, 0, MAX_SCORE):
        return (ERR_RANGE, None)
    if not in_range(spend, 0, MAX_SPEND):
        return (ERR_RANGE, None)
    vendor = {"id": vid, "name": name, "tier": tier, "score": score, "spend": spend}
    return (None, vendor)


def parse_update(tokens):
    if len(tokens) != 4:
        return (ERR_SYNTAX, None)
    vid = parse_uint(tokens[1])
    field = tokens[2]
    value = tokens[3]
    if vid is None or not valid_field(field):
        return (ERR_ARG, None)
    if not in_range(vid, 1, MAX_ID):
        return (ERR_RANGE, None)
    if field == "name":
        if not valid_name(value):
            return (ERR_ARG, None)
        return (None, (vid, field, value))
    if field == "tier":
        if not valid_tier(value):
            return (ERR_ARG, None)
        return (None, (vid, field, value))
    number = parse_uint(value)
    if number is None:
        return (ERR_ARG, None)
    limit = MAX_SCORE if field == "score" else MAX_SPEND
    if not in_range(number, 0, limit):
        return (ERR_RANGE, None)
    return (None, (vid, field, number))


def parse_review(tokens):
    if len(tokens) != 3:
        return (ERR_SYNTAX, None)
    vid = parse_uint(tokens[1])
    delta = parse_int(tokens[2])
    if vid is None or delta is None:
        return (ERR_ARG, None)
    if not in_range(vid, 1, MAX_ID):
        return (ERR_RANGE, None)
    if not in_range(delta, -MAX_DELTA, MAX_DELTA):
        return (ERR_RANGE, None)
    return (None, (vid, delta))


def parse_top(tokens):
    if len(tokens) != 2 and len(tokens) != 3:
        return (ERR_SYNTAX, None)
    limit = parse_uint(tokens[1])
    if limit is None:
        return (ERR_ARG, None)
    if not in_range(limit, 1, MAX_ID):
        return (ERR_RANGE, None)
    tier = None
    if len(tokens) == 3:
        if not valid_tier(tokens[2]):
            return (ERR_ARG, None)
        tier = tokens[2]
    return (None, (limit, tier))


def parse_list(tokens):
    if len(tokens) != 2:
        return (ERR_SYNTAX, None)
    if not valid_tier(tokens[1]):
        return (ERR_ARG, None)
    return (None, tokens[1])


def parse_alerts(tokens):
    if len(tokens) != 1:
        return (ERR_SYNTAX, None)
    return (None, None)
