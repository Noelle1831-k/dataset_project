"""Tokenizer and strict scalar parsers for the scale builder line protocol."""

MAX_ID_LEN = 16
MAX_TOKENS = 8
INT_LIMIT = 1000000
INT_CHARS = 12


def tokenize(line):
    tokens = []
    current = ""
    for ch in line:
        if ord(ch) <= 32:
            if current:
                tokens.append(current)
                current = ""
        else:
            current += ch
    if current:
        tokens.append(current)
    return tokens


def parse_int(token):
    if not token or len(token) > INT_CHARS:
        return None
    sign = 1
    start = 0
    if token[0] == "+" or token[0] == "-":
        if token[0] == "-":
            sign = -1
        start = 1
    if start >= len(token):
        return None
    value = 0
    index = start
    while index < len(token):
        ch = token[index]
        code = ord(ch)
        if code < 48 or code > 57:
            return None
        value = value * 10 + (code - 48)
        if value > INT_LIMIT + 1:
            return None
        index += 1
    return sign * value


def valid_id(token):
    if not token or len(token) > MAX_ID_LEN:
        return False
    for ch in token:
        code = ord(ch)
        if 97 <= code <= 122:
            continue
        if 48 <= code <= 57:
            continue
        if code == 95:
            continue
        return False
    return True


def failure(req):
    return "ERR " + (req.error or "SYNTAX")


def read_command(line):
    tokens = tokenize(line)
    if not tokens:
        return None
    return tokens[0].upper()


class Request:
    """Parsed command with helpers that emit a single canned error code."""

    def __init__(self, tokens):
        self.tokens = tokens
        self.error = None

    def arity(self, expected):
        if len(self.tokens) != expected:
            self.error = "SYNTAX"
            return False
        return True

    def ident(self, index):
        if not valid_id(self.tokens[index]):
            self.error = "SYNTAX"
            return None
        return self.tokens[index]

    def integer(self, index):
        value = parse_int(self.tokens[index])
        if value is None:
            self.error = "SYNTAX"
            return None
        return value

    def ranged(self, index, low, high):
        value = self.integer(index)
        if value is None:
            return None
        if value < low or value > high:
            self.error = "DOMAIN"
            return None
        return value
