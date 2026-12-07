"""Strict token and argument parsing shared by the command handlers."""

class ParseError(Exception):
    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    return line.strip().split()


def is_id(text):
    if not text or len(text) > 16:
        return False
    for ch in text:
        if not (ch.isascii() and (ch.isalnum() or ch == "_")):
            return False
    return True


def parse_int(text, low, high):
    sign = 1
    digits = text
    if digits.startswith("-"):
        sign = -1
        digits = digits[1:]
    if not digits or (len(digits) > 1 and digits[0] == "0"):
        raise ParseError("ERR_VALUE")
    for ch in digits:
        if ch < "0" or ch > "9":
            raise ParseError("ERR_VALUE")
    value = sign * int(digits)
    if value < low or value > high:
        raise ParseError("ERR_VALUE")
    return value


def parse_team(text, allow_all=False):
    if text in ("A", "B") or (allow_all and text == "ALL"):
        return text
    raise ParseError("ERR_TEAM")


def parse_status(text):
    if text in ("ALIVE", "DEAD", "ALL"):
        return text
    raise ParseError("ERR_STATUS")


def parse_add(args):
    if len(args) != 6:
        raise ParseError("ERR_ARG_COUNT")
    ident, team = args[0], args[1]
    if not is_id(ident):
        raise ParseError("ERR_ID")
    squad = parse_team(team)
    hp = parse_int(args[2], 1, 5000)
    atk = parse_int(args[3], 0, 1000)
    deff = parse_int(args[4], 0, 1000)
    spd = parse_int(args[5], 0, 1000)
    return ident, squad, hp, atk, deff, spd


def parse_update(args):
    if len(args) != 3:
        raise ParseError("ERR_ARG_COUNT")
    ident, field, raw = args
    if not is_id(ident):
        raise ParseError("ERR_ID")
    if field not in ("hp", "atk", "def", "spd", "team"):
        raise ParseError("ERR_FIELD")
    if field == "team":
        value = parse_team(raw)
    elif field == "hp":
        value = parse_int(raw, 1, 5000)
    else:
        value = parse_int(raw, 0, 1000)
    return ident, field, value


def parse_query(args):
    if len(args) != 2:
        raise ParseError("ERR_ARG_COUNT")
    return parse_team(args[0], True), parse_status(args[1])


def parse_rank(args):
    if len(args) != 1:
        raise ParseError("ERR_ARG_COUNT")
    return parse_int(args[0], 1, 64)


def parse_stats(args):
    if len(args) != 1:
        raise ParseError("ERR_ARG_COUNT")
    return parse_team(args[0], True)
