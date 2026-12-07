"""Tokenization and validation helpers for the traffic protocol."""

STATUS_VALUES = ("FREE", "MODERATE", "HEAVY", "SEVERE")


def split_tokens(line):
    text = line.strip()
    if not text:
        return []
    return text.split()


def parse_int(token):
    if not token:
        return None
    body = token[1:] if token[0] == "-" else token
    if not body:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    try:
        return int(token)
    except ValueError:
        return None


def valid_id(token):
    if len(token) < 1 or len(token) > 16:
        return False
    for ch in token:
        good = ("a" <= ch <= "z") or ("A" <= ch <= "Z")
        good = good or ("0" <= ch <= "9") or ch == "_" or ch == "-"
        if not good:
            return False
    return True


def valid_name(token):
    if len(token) < 1 or len(token) > 32:
        return False
    for ch in token:
        good = ("a" <= ch <= "z") or ("A" <= ch <= "Z")
        good = good or ("0" <= ch <= "9")
        good = good or ch == "_" or ch == "-" or ch == "."
        if not good:
            return False
    return True


def valid_status(token):
    return token in STATUS_VALUES


def parse_args(tokens, count):
    if len(tokens) != count:
        return None
    return tokens[1:]


def int_field(token, low, high):
    value = parse_int(token)
    if value is None:
        return None, "ERR SYNTAX"
    if value < low or value > high:
        return None, "ERR RANGE"
    return value, None
