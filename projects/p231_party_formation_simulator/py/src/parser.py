"""Tokenizing, integer scanning and domain validation helpers."""

ROLES = ["TANK", "HEALER", "DPS", "CASTER", "SUPPORT"]
METRICS = ["atk", "defn", "util", "total"]
FIELDS = ["atk", "defn", "util", "role", "name"]
STAT_MIN = 0
STAT_MAX = 999
ID_MAX = 12
NAME_MAX = 16
K_MIN = 1
K_MAX = 5
MAX_HEROES = 12
INT_LIMIT = 1000000


def tokenize(line):
    """Split a raw stdin line into whitespace separated tokens."""
    tokens = []
    for raw in line.split():
        tokens.append(raw)
    return tokens


def is_ascii_alnum(ch):
    return ("0" <= ch <= "9") or ("A" <= ch <= "Z") or ("a" <= ch <= "z")


def parse_int(token):
    """Return (ok, value) for one signed decimal token, no underscores."""
    if not token:
        return False, 0
    sign = 1
    body = token
    first = body[0]
    if first == "-":
        sign = -1
        body = body[1:]
    elif first == "+":
        body = body[1:]
    if not body:
        return False, 0
    value = 0
    for ch in body:
        if ch < "0" or ch > "9":
            return False, 0
        value = value * 10 + (ord(ch) - 48)
        if value > INT_LIMIT:
            return False, 0
    return True, sign * value


def valid_id(token):
    if len(token) < 1 or len(token) > ID_MAX:
        return False
    for ch in token:
        if not (is_ascii_alnum(ch) or ch == "_"):
            return False
    return True


def valid_name(token):
    if len(token) < 1 or len(token) > NAME_MAX:
        return False
    for ch in token:
        code = ord(ch)
        if code < 33 or code > 126:
            return False
    return True


def valid_role(token):
    for role in ROLES:
        if role == token:
            return True
    return False


def role_index(token):
    idx = 0
    for role in ROLES:
        if role == token:
            return idx
        idx += 1
    return -1


def valid_metric(token):
    return token in METRICS


def valid_field(token):
    return token in FIELDS


def stat_ok(value):
    if value < STAT_MIN or value > STAT_MAX:
        return False
    return True
