class ParseError(Exception):
    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_line(line):
    tokens = []
    for token in line.strip().split():
        tokens.append(token)
    return tokens


def is_word_char(ch):
    if "a" <= ch <= "z" or "A" <= ch <= "Z":
        return True
    if "0" <= ch <= "9":
        return True
    return ch == "_" or ch == "-"


def parse_int(token, low, high):
    if token == "":
        raise ParseError("ARG")
    start = 1 if token[0] in "+-" else 0
    if start == len(token):
        raise ParseError("ARG")
    for i in range(start, len(token)):
        if token[i] < "0" or token[i] > "9":
            raise ParseError("ARG")
    value = int(token)
    if value < low or value > high:
        raise ParseError("ARG")
    return value


def parse_word(token, max_len=16):
    if len(token) < 1 or len(token) > max_len:
        raise ParseError("ARG")
    for ch in token:
        if not is_word_char(ch):
            raise ParseError("ARG")
    return token


def require_count(tokens, count):
    if len(tokens) != count:
        raise ParseError("ARG")
