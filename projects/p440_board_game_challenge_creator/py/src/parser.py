"""Strict line-protocol token and scalar parsers."""


class ParseError(Exception):
    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    text = line.strip()
    if text == "":
        return []
    return text.split()


def parse_int(text, low, high):
    if text == "":
        raise ParseError("BAD_ARGS")
    sign = 1
    body = text
    if text[0] == "+":
        body = text[1:]
    elif text[0] == "-":
        sign = -1
        body = text[1:]
    if body == "" or not body.isdigit():
        raise ParseError("BAD_ARGS")
    value = sign * int(body)
    if value < low or value > high:
        raise ParseError("RANGE")
    return value


def parse_id(text):
    if len(text) < 1 or len(text) > 16:
        raise ParseError("BAD_ID")
    for ch in text:
        if not (ch.isalpha() or ch.isdigit() or ch == "_" or ch == "-"):
            raise ParseError("BAD_ID")
    return text


def parse_flag(text):
    if text == "0":
        return 0
    if text == "1":
        return 1
    raise ParseError("BAD_FLAG")


def parse_claim_list(text, known):
    if text == "-":
        return []
    claims = []
    seen = set()
    for part in text.split(","):
        mid = parse_id(part)
        if mid in seen:
            raise ParseError("DUP_CLAIM")
        if mid not in known:
            raise ParseError("UNKNOWN_MISSION")
        seen.add(mid)
        claims.append(mid)
    return claims


def need_count(tokens, count):
    if len(tokens) != count:
        raise ParseError("BAD_ARGS")
