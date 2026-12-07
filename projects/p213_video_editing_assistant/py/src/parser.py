"""Token and scalar parsing helpers for the line protocol."""


def split_line(line):
    text = line.strip()
    if not text:
        return []
    return text.split()


def parse_int(token, low, high):
    if token is None or token == "":
        return None
    start = 0
    if token[0] == "-" or token[0] == "+":
        start = 1
    if start >= len(token):
        return None
    i = start
    while i < len(token):
        ch = token[i]
        if ch < "0" or ch > "9":
            return None
        i += 1
    value = int(token)
    if value < low or value > high:
        return None
    return value


def valid_id(token):
    if token is None or len(token) == 0 or len(token) > 32:
        return False
    i = 0
    while i < len(token):
        ch = token[i]
        if not (("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9")):
            if ch != "_" and ch != "-":
                return False
        i += 1
    return True


def arity(tokens, expected):
    return len(tokens) == expected


def command_of(tokens):
    if len(tokens) == 0:
        return ""
    return tokens[0]
