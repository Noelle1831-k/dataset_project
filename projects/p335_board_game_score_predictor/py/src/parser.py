"""Tokenizer plus integer and domain validation helpers."""

GAME_TYPES = ("ARENA", "RACE", "PUZZLE", "COOP")
STRATEGIES = ("AGGR", "BALA", "DEFE", "ADPT")


def split_tokens(line):
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def parse_int(text, low, high):
    if text is None or text == "":
        return None
    body = text
    sign = 1
    if body[0] == "-":
        sign = -1
        body = body[1:]
    elif body[0] == "+":
        body = body[1:]
    if body == "" or not body.isdigit():
        return None
    value = sign * int(body)
    if value < low or value > high:
        return None
    return value


def parse_id(text):
    return parse_int(text, 1, 1000000)


def parse_name(text):
    if len(text) < 1 or len(text) > 24:
        return None
    for ch in text:
        if not ch.isascii():
            return None
        if not (ch.isalnum() or ch == "_"):
            return None
    return text


def trunc_div(num, den):
    if den <= 0:
        return 0
    sign = -1 if num < 0 else 1
    return sign * (abs(num) // den)


def clamp(value, low, high):
    if value < low:
        return low
    if value > high:
        return high
    return value


def game_base(gtype):
    if gtype == "ARENA":
        return 500
    elif gtype == "RACE":
        return 450
    elif gtype == "PUZZLE":
        return 400
    elif gtype == "COOP":
        return 350
    return 0


def strategy_bonus(strategy):
    if strategy == "AGGR":
        return 40
    elif strategy == "BALA":
        return 20
    elif strategy == "DEFE":
        return 10
    elif strategy == "ADPT":
        return 30
    return 0


def is_game_type(value):
    return value in GAME_TYPES


def is_strategy(value):
    return value in STRATEGIES
