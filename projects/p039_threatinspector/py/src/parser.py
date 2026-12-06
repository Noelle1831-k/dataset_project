"""Tokenizing and strict primitive parsing for the ThreatInspector CLI."""

CLASSES = ("clean", "pup", "suspicious", "malware", "ransomware")
CLASS_WEIGHT = {"clean": 10, "pup": 30, "suspicious": 45, "malware": 80, "ransomware": 95}
MAX_ID = 24
MAX_NAME = 40


def tokenize(line):
    stripped = line.strip()
    if stripped == "":
        return []
    return stripped.split()


def parse_int(token, low, high):
    if token is None:
        return None
    text = token.strip()
    if text == "":
        return None
    sign = 1
    digits = text
    if text[0] == "+":
        digits = text[1:]
    elif text[0] == "-":
        sign = -1
        digits = text[1:]
    if digits == "":
        return None
    for ch in digits:
        if ch < "0" or ch > "9":
            return None
    value = sign * int(digits)
    if value < low or value > high:
        return None
    return value


def parse_id(token):
    if token is None or len(token) == 0 or len(token) > MAX_ID:
        return None
    for ch in token:
        if ("a" <= ch <= "z") or ("A" <= ch <= "Z"):
            continue
        if ("0" <= ch <= "9") or ch in "_.:-":
            continue
        return None
    return token


def parse_name(token):
    if token is None or len(token) == 0 or len(token) > MAX_NAME:
        return None
    for ch in token:
        code = ord(ch)
        if code < 33 or code > 126:
            return None
    return token


def parse_class(token):
    if token in CLASS_WEIGHT:
        return token
    return None


def parse_flags(token):
    return parse_int(token, 0, 15)


def validate_arity(tokens, expected):
    return len(tokens) == expected


def error_line(code):
    return ["ERR " + code]
