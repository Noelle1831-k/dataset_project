"""Line tokenizer and primitive argument validation for the dice tower."""

MIN_SIDES = 2
MAX_SIDES = 100
MAX_DICE = 20
MAX_LEVELS = 10
MAX_SEED = 1000000000


def tokenize(line):
    tokens = []
    for chunk in line.strip().split(" "):
        if chunk != "":
            tokens.append(chunk)
    return tokens


def parse_int(token):
    text = token.strip()
    if text == "":
        return None
    sign = 1
    if text[0] == "-":
        sign = -1
        text = text[1:]
    elif text[0] == "+":
        text = text[1:]
    if text == "":
        return None
    value = 0
    for ch in text:
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > 2000000000:
            return None
    return sign * value


def in_range(value, low, high):
    return value >= low and value <= high


def parse_args(tokens, wanted):
    if len(tokens) != wanted + 1:
        return None
    values = []
    for token in tokens[1:]:
        number = parse_int(token)
        if number is None:
            return None
        values.append(number)
    return values


def config_error(sides, dice, levels):
    if not in_range(sides, MIN_SIDES, MAX_SIDES):
        return "BAD_RANGE"
    if not in_range(dice, 1, MAX_DICE):
        return "BAD_RANGE"
    if not in_range(levels, 0, MAX_LEVELS):
        return "BAD_RANGE"
    return None
