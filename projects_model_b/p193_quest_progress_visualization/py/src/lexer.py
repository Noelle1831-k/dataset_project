"""Token decoding and bound checks for the quest CLI line protocol."""

MAX_OBJECTIVES = 4
MAX_REWARD = 100000
MAX_TARGET = 1000
MAX_AMOUNT = 1000
MAX_ROLLBACK = 100
MAX_LIMIT = 50


class LexError(Exception):
    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    return line.strip().split()


def parse_int(token, low, high):
    try:
        value = int(token, 10)
    except (TypeError, ValueError):
        raise LexError("SYNTAX")
    if str(value) != token and not (token.startswith("+") and str(value) == token[1:]):
        raise LexError("SYNTAX")
    if value < low or value > high:
        raise LexError("ARG")
    return value


def valid_quest_id(token):
    if not 1 <= len(token) <= 16:
        return False
    if not token[0].isascii() or not token[0].isalnum():
        return False
    for ch in token[1:]:
        if not ch.isascii() or not (ch.isalnum() or ch in "_-"):
            return False
    return True


def parse_quest_id(token):
    if not valid_quest_id(token):
        raise LexError("ARG")
    return token


def parse_targets(token):
    parts = token.split(",")
    if len(parts) < 1 or len(parts) > MAX_OBJECTIVES:
        raise LexError("ARG")
    targets = []
    for part in parts:
        targets.append(parse_int(part, 1, MAX_TARGET))
    return targets


def split_key_value(token):
    if token.count("=") != 1:
        raise LexError("SYNTAX")
    key, value = token.split("=", 1)
    if not key or not value:
        raise LexError("SYNTAX")
    return key, value


def parse_filters(tokens):
    allowed = {"status", "min", "max", "sort", "dir", "limit"}
    raw = {}
    for token in tokens:
        key, value = split_key_value(token)
        if key not in allowed:
            raise LexError("ARG")
        if key in raw:
            raise LexError("SYNTAX")
        raw[key] = value
    result = {"status": None, "min": 0, "max": MAX_REWARD, "sort": "id", "dir": "asc", "limit": MAX_LIMIT}
    if "status" in raw:
        status = raw["status"]
        if status not in ("ACTIVE", "READY", "COMPLETED"):
            raise LexError("ARG")
        result["status"] = status
    if "min" in raw:
        result["min"] = parse_int(raw["min"], 0, MAX_REWARD)
    if "max" in raw:
        result["max"] = parse_int(raw["max"], 0, MAX_REWARD)
    if result["min"] > result["max"]:
        raise LexError("ARG")
    if "sort" in raw:
        if raw["sort"] not in ("reward", "progress", "id"):
            raise LexError("ARG")
        result["sort"] = raw["sort"]
    if "dir" in raw:
        if raw["dir"] not in ("asc", "desc"):
            raise LexError("ARG")
        result["dir"] = raw["dir"]
    if "limit" in raw:
        result["limit"] = parse_int(raw["limit"], 1, MAX_LIMIT)
    return result
