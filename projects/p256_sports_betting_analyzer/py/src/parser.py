import re

_ID_RE = re.compile(r"^[A-Za-z0-9_-]{1,24}$")


def split_line(line):
    return line.strip().split()


def parse_int(token):
    try:
        return int(token, 10)
    except (TypeError, ValueError):
        return None


def positive_int(token):
    value = parse_int(token)
    if value is None or value <= 0:
        return None
    return value


def nonnegative_int(token):
    value = parse_int(token)
    if value is None or value < 0:
        return None
    return value


def valid_id(token):
    return bool(token) and _ID_RE.match(token) is not None


def valid_team(token):
    if not token or len(token) > 24:
        return False
    for char in token:
        if not (char.isalnum() or char in "_-."):
            return False
    return True


def parse_outcome(token):
    value = token.upper()
    if value in ("H", "D", "A"):
        return value
    return None


def parse_odds(token):
    value = parse_int(token)
    if value is None or value < 101 or value > 100000:
        return None
    return value


def parse_form(token):
    value = parse_int(token)
    if value is None or value < 0 or value > 100:
        return None
    return value


def token_count(tokens, expected):
    return len(tokens) == expected
