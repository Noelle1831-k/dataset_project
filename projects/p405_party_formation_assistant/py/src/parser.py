"""Strict line tokenizer and argument parsers for the party assistant."""

CLASSES = ("tank", "healer", "dps", "mage", "rogue", "support")


def tokenize(line):
    return line.split()


def parse_int(token):
    if not token:
        return None
    text = token
    sign = 1
    if text[0] == "-":
        sign = -1
        text = text[1:]
        if not text:
            return None
    elif text[0] == "+":
        text = text[1:]
        if not text:
            return None
    if not text.isdigit():
        return None
    value = 0
    for ch in text:
        value = value * 10 + (ord(ch) - 48)
    return sign * value


def valid_class(cls):
    return cls in CLASSES


def valid_name(name):
    if len(name) < 1 or len(name) > 16:
        return False
    for ch in name:
        if ch.isalnum():
            continue
        if ch == "_" or ch == "-":
            continue
        return False
    return True


def in_range(value, low, high):
    return value is not None and low <= value <= high


def parse_add(tokens):
    if len(tokens) != 6:
        return None
    cid = parse_int(tokens[1])
    power = parse_int(tokens[4])
    synergy = parse_int(tokens[5])
    if not in_range(cid, 1, 9999):
        return None
    if not valid_name(tokens[2]):
        return None
    if not in_range(power, 0, 999) or not in_range(synergy, 0, 999):
        return None
    return cid, tokens[2], tokens[3], power, synergy


def parse_set(tokens):
    if len(tokens) != 4:
        return None
    cid = parse_int(tokens[1])
    power = parse_int(tokens[2])
    synergy = parse_int(tokens[3])
    if not in_range(cid, 1, 9999):
        return None
    if not in_range(power, 0, 999) or not in_range(synergy, 0, 999):
        return None
    return cid, power, synergy


def parse_maxsize(tokens):
    if len(tokens) != 2:
        return None
    return parse_int(tokens[1])


def parse_top(tokens):
    if len(tokens) != 2:
        return None
    return parse_int(tokens[1])
