class AppError(Exception):
    def __init__(self, code):
        super().__init__(code)
        self.code = code


class ParseError(AppError):
    pass


def parse_int(text):
    if not text:
        raise ParseError("ARG")
    start = 0
    if text[0] == "+" or text[0] == "-":
        start = 1
    if start >= len(text):
        raise ParseError("ARG")
    for ch in text[start:]:
        if ch < "0" or ch > "9":
            raise ParseError("ARG")
    value = int(text)
    if value < -2147483648 or value > 2147483647:
        raise ParseError("RANGE")
    return value


def require_int(text, low, high):
    value = parse_int(text)
    if value < low or value > high:
        raise ParseError("RANGE")
    return value


def parse_token(text, limit):
    if not text or len(text) > limit:
        raise ParseError("ARG")
    for ch in text:
        if not (("a" <= ch <= "z") or ("A" <= ch <= "Z")
                or ("0" <= ch <= "9") or ch == "_" or ch == "-"):
            raise ParseError("ARG")
    return text


def parse_sport(text):
    if not text or len(text) > 16:
        raise ParseError("ARG")
    for ch in text:
        if ch < "a" or ch > "z":
            raise ParseError("ARG")
    return text


def parse_add(args):
    if len(args) != 7:
        raise ParseError("SYNTAX")
    return {
        "id": parse_token(args[0], 24),
        "sport": parse_sport(args[1]),
        "player": parse_token(args[2], 32),
        "goals": require_int(args[3], 0, 99),
        "assists": require_int(args[4], 0, 99),
        "minutes": require_int(args[5], 0, 240),
        "rating": require_int(args[6], 0, 100),
    }


def parse_update(args):
    if len(args) != 5:
        raise ParseError("SYNTAX")
    return {
        "id": parse_token(args[0], 24),
        "goals": require_int(args[1], 0, 99),
        "assists": require_int(args[2], 0, 99),
        "minutes": require_int(args[3], 0, 240),
        "rating": require_int(args[4], 0, 100),
    }


def parse_id(args):
    if len(args) != 1:
        raise ParseError("SYNTAX")
    return parse_token(args[0], 24)


def parse_list(args):
    if len(args) > 2:
        raise ParseError("SYNTAX")
    sport = parse_sport(args[0]) if args else None
    minimum = require_int(args[1], 0, 100) if len(args) == 2 else None
    return sport, minimum


def parse_top(args):
    if len(args) < 1 or len(args) > 2:
        raise ParseError("SYNTAX")
    k = require_int(args[0], 1, 1000)
    sport = parse_sport(args[1]) if len(args) == 2 else None
    return k, sport


def parse_stats(args):
    if len(args) > 1:
        raise ParseError("SYNTAX")
    sport = parse_sport(args[0]) if args else None
    return sport
