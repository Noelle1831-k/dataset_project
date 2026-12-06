"""Token and integer parsing helpers shared by all command handlers."""


class ParseError(Exception):
    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_line(line):
    text = line.strip()
    if not text:
        return []
    return text.split()


def parse_int(token, low, high, code="ERR ARG"):
    if not token:
        raise ParseError(code)
    start = 1 if token[0] in "+-" else 0
    if start == len(token):
        raise ParseError(code)
    for ch in token[start:]:
        if ch < "0" or ch > "9":
            raise ParseError(code)
    value = int(token)
    if value < low or value > high:
        raise ParseError("ERR RANGE")
    return value


def parse_word(token, code="ERR ARG"):
    if not token or len(token) > 40:
        raise ParseError(code)
    for ch in token:
        if ch.isspace() or ch in "\r\n":
            raise ParseError(code)
    return token


def parse_status(token):
    value = token.lower()
    if value not in ("all", "unread", "reading", "read"):
        raise ParseError("ERR ARG")
    return value


def parse_field(token):
    value = token.upper()
    if value not in ("TITLE", "GENRE", "TOTAL", "PRIORITY"):
        raise ParseError("ERR ARG")
    return value


def require_count(tokens, expected, code="ERR SYNTAX"):
    if len(tokens) != expected:
        raise ParseError(code)
