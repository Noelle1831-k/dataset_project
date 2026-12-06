"""Tokenizer plus strict integer and identifier validators for the CLI."""

MAX_ID_LEN = 31
MAX_NAME_LEN = 63
MAX_CATEGORY_LEN = 31
INT_LIMIT = 1000000000000
DIGITS = "0123456789"
ALPHA = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ"


def tokenize(line):
    tokens = []
    current = ""
    for ch in line:
        if ch == " " or ch == "\t" or ch == "\r" or ch == "\n":
            if current != "":
                tokens.append(current)
                current = ""
        else:
            current += ch
    if current != "":
        tokens.append(current)
    return tokens


def parse_int(token):
    if token is None or token == "":
        return None
    idx = 0
    negative = False
    if token[0] == "-":
        negative = True
        idx = 1
    if idx >= len(token):
        return None
    value = 0
    while idx < len(token):
        ch = token[idx]
        if ch not in DIGITS:
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > INT_LIMIT:
            return None
        idx += 1
    return -value if negative else value


def is_ident(token, max_len):
    if token is None or token == "" or len(token) > max_len:
        return False
    for ch in token:
        if ch in DIGITS or ch in ALPHA or ch == "_":
            continue
        return False
    return True


def is_number(token):
    return parse_int(token) is not None
