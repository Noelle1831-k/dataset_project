"""Tokenization and strict primitive validators for the CustomFit protocol."""

ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"
GOALS = ("strength", "cardio", "mobility", "loss")
CATEGORIES = ("strength", "cardio", "mobility")


def tokenize(line):
    return line.strip().split()


def valid_id(token):
    if token is None or len(token) < 1 or len(token) > 16:
        return False
    for ch in token:
        if ch not in ID_CHARS:
            return False
    return True


def valid_name(token):
    if token is None or len(token) < 1 or len(token) > 24:
        return False
    for ch in token:
        if ch not in ID_CHARS:
            return False
    return True


def parse_int(token):
    if token is None or len(token) == 0:
        return None
    pos = 0
    if token[0] == "+" or token[0] == "-":
        pos = 1
        if len(token) == 1:
            return None
    while pos < len(token):
        ch = token[pos]
        if ch < "0" or ch > "9":
            return None
        pos += 1
    try:
        return int(token)
    except ValueError:
        return None


def in_range(token, low, high):
    value = parse_int(token)
    if value is None or value < low or value > high:
        return None
    return value


def parse_profile(args):
    if len(args) != 4:
        return None, "ARG_COUNT"
    if not valid_id(args[0]):
        return None, "INVALID_ID"
    level = in_range(args[1], 1, 10)
    if level is None:
        return None, "INVALID_LEVEL"
    if args[2] not in GOALS:
        return None, "INVALID_GOAL"
    minutes = in_range(args[3], 15, 180)
    if minutes is None:
        return None, "INVALID_MINUTES"
    return {"uid": args[0], "level": level, "goal": args[2], "minutes": minutes}, None


def parse_add(args):
    if len(args) != 5:
        return None, "ARG_COUNT"
    if not valid_id(args[0]):
        return None, "INVALID_ID"
    if not valid_name(args[1]):
        return None, "INVALID_NAME"
    if args[2] not in CATEGORIES:
        return None, "INVALID_CATEGORY"
    intensity = in_range(args[3], 1, 10)
    if intensity is None:
        return None, "INVALID_INTENSITY"
    duration = in_range(args[4], 5, 120)
    if duration is None:
        return None, "INVALID_DURATION"
    return {
        "eid": args[0],
        "name": args[1],
        "category": args[2],
        "intensity": intensity,
        "duration": duration,
    }, None


def parse_log(args):
    if len(args) != 4:
        return None, "ARG_COUNT"
    if not valid_id(args[0]):
        return None, "INVALID_ID"
    if not valid_id(args[1]):
        return None, "INVALID_ID"
    day = in_range(args[2], 1, 366)
    if day is None:
        return None, "INVALID_DAY"
    minutes = in_range(args[3], 1, 240)
    if minutes is None:
        return None, "INVALID_MINUTES"
    return {"uid": args[0], "eid": args[1], "day": day, "minutes": minutes}, None


def parse_query(args):
    if len(args) != 2:
        return None, "ARG_COUNT"
    if not valid_id(args[0]):
        return None, "INVALID_ID"
    if args[1] not in ("all",) + CATEGORIES:
        return None, "INVALID_CATEGORY"
    return {"uid": args[0], "category": args[1]}, None
