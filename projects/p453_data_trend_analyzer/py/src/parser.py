"""Strict integer and token parsing for the line protocol."""

MAX_VALUES = 512


class ParseError(Exception):
    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    return line.strip().split()


def parse_int(text, low, high):
    if not text:
        raise ParseError("BAD_INT")
    sign = 1
    body = text
    if text[0] in "+-":
        if text[0] == "-":
            sign = -1
        body = text[1:]
    if not body:
        raise ParseError("BAD_INT")
    for ch in body:
        if ch < "0" or ch > "9":
            raise ParseError("BAD_INT")
    value = sign * int(body)
    if value < low or value > high:
        raise ParseError("RANGE")
    return value


def parse_name(text):
    if len(text) < 1 or len(text) > 24:
        raise ParseError("BAD_NAME")
    for ch in text:
        if not (("a" <= ch <= "z") or ("A" <= ch <= "Z") or
                ("0" <= ch <= "9") or ch in "_-"):
            raise ParseError("BAD_NAME")
    return text


def parse_values(csv):
    parts = csv.split(",")
    if len(parts) < 2 or len(parts) > MAX_VALUES:
        raise ParseError("BAD_VALUES")
    values = []
    for part in parts:
        if part == "":
            raise ParseError("BAD_VALUES")
        try:
            values.append(parse_int(part, -1000000, 1000000))
        except ParseError as exc:
            if exc.code == "RANGE":
                raise ParseError("BAD_VALUES")
            raise
    return values
