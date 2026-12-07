"""Tokenizing and primitive argument validation helpers."""

ROLES = ("tank", "healer", "dps", "support", "control")
ROLE_BONUS = {"tank": 5, "healer": 7, "dps": 3, "support": 4, "control": 6}
ALNUM = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_"


def tokenize(line):
    text = line.strip()
    if not text:
        return None
    return text.split()


def parse_int(token):
    if token is None:
        return None
    text = token.strip()
    if not text:
        return None
    start = 0
    if text[0] == "-" or text[0] == "+":
        start = 1
    if start >= len(text):
        return None
    for index in range(start, len(text)):
        if text[index] < "0" or text[index] > "9":
            return None
    value = int(text, 10)
    if value < -2147483648 or value > 2147483647:
        return None
    return value


def valid_token(token, limit):
    if token is None:
        return False
    if len(token) == 0 or len(token) > limit:
        return False
    for char in token:
        if char not in ALNUM:
            return False
    return True


def valid_role(token):
    if token is None:
        return None
    lowered = token.lower()
    for role in ROLES:
        if role == lowered:
            return role
    return None


def in_range(value, low, high):
    if value is None:
        return False
    return value >= low and value <= high
