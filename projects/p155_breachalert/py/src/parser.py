"""Strict tokenizer and argument validators for the BreachAlert protocol."""

VALID_STATES = ("OPEN", "TRIAGED", "CLOSED")
MAX_ID = 1000000
MAX_RISK = 10000


def tokenize(line):
    return line.split()


def parse_int(text):
    if text is None or text == "":
        return None
    start = 1 if text[0] == "-" else 0
    if start >= len(text):
        return None
    if len(text) - start > 15:
        return None
    for i in range(start, len(text)):
        if text[i] < "0" or text[i] > "9":
            return None
    value = 0
    for i in range(start, len(text)):
        value = value * 10 + (ord(text[i]) - 48)
    if start == 1:
        return -value
    return value


def parse_id(text):
    value = parse_int(text)
    if value is None:
        return None, "ERR ARG"
    if value < 1 or value > MAX_ID:
        return None, "ERR RANGE"
    return value, None


def parse_sev(text):
    value = parse_int(text)
    if value is None:
        return None, "ERR ARG"
    if value < 1 or value > 5:
        return None, "ERR RANGE"
    return value, None


def parse_risk(text):
    value = parse_int(text)
    if value is None:
        return None, "ERR ARG"
    if value < 0 or value > MAX_RISK:
        return None, "ERR RANGE"
    return value, None


def parse_state(text):
    if text in VALID_STATES:
        return text, None
    return None, "ERR ARG"


def parse_asset(text):
    if text is None or len(text) < 1 or len(text) > 32:
        return None, "ERR ARG"
    for ch in text:
        if not (ch.isascii() and (ch.isalnum() or ch == "_" or ch == "-")):
            return None, "ERR ARG"
    return text, None


def parse_filter_state(text):
    if text == "*" or text == "ANY":
        return "*", None
    return parse_state(text)
