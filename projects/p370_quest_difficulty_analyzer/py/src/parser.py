"""Line tokenizer and primitive argument validation helpers."""

MAX_ENEMY = 10000
MAX_SKILLS = 100
MAX_TIME = 10000
MIN_TIME = 1
MAX_LIMIT = 10000


def tokenize(line):
    """Split a raw protocol line into whitespace separated tokens."""
    return line.strip().split()


def parse_uint(token):
    """Return a non-negative int for a pure decimal token, else None."""
    if token is None or token == "":
        return None
    if not token.isdigit():
        return None
    value = int(token)
    if value > 1000000000:
        return None
    return value


def valid_id(token):
    """An identifier must be non-empty and use only safe characters."""
    if token is None or len(token) == 0 or len(token) > 32:
        return False
    for ch in token:
        if ch.isalpha() and ch.isascii():
            continue
        if ch.isdigit() and ch.isascii():
            continue
        if ch == "_" or ch == "-":
            continue
        return False
    return True


def in_range(value, low, high):
    return value is not None and value >= low and value <= high


def parse_quest_params(tokens):
    """Parse the three quest parameters, returning None on syntax failure."""
    if len(tokens) != 3:
        return None
    enemy = parse_uint(tokens[0])
    skills = parse_uint(tokens[1])
    limit = parse_uint(tokens[2])
    if enemy is None or skills is None or limit is None:
        return None
    return enemy, skills, limit


def params_in_range(params):
    if params is None:
        return False
    enemy, skills, limit = params
    if not in_range(enemy, 0, MAX_ENEMY):
        return False
    if not in_range(skills, 0, MAX_SKILLS):
        return False
    if not in_range(limit, MIN_TIME, MAX_TIME):
        return False
    return True


def parse_count(tokens, default_value):
    if len(tokens) == 0:
        return default_value
    if len(tokens) != 1:
        return None
    return parse_uint(tokens[0])
