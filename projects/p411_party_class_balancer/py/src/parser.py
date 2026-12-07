"""Strict token parsing shared by the Python reference engine."""

ROLES = ("TANK", "HEAL", "DPS", "SUPPORT")
MAX_ID = 16


def parse_int(text, low, high):
    if not text:
        return None
    if text[0] in "+-":
        body = text[1:]
    else:
        body = text
    if not body:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = int(text)
    if value < low or value > high:
        return None
    return value


def valid_id(text):
    if len(text) == 0 or len(text) > MAX_ID:
        return False
    for ch in text:
        if not (("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9") or ch == "_"):
            return False
    return True


def valid_role(text):
    return text in ROLES


def expect_args(tokens, count):
    if len(tokens) != count:
        return None
    return tokens[1:]
