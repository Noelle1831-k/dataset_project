"""Tokenizer plus strict integer and identifier parsing helpers."""

MAX_TOKEN_LEN = 9
ID_MIN_LEN = 1
ID_MAX_LEN = 16

OK_STATUS = 0
SYNTAX_STATUS = 1
RANGE_STATUS = 2


def tokenize(line):
    tokens = []
    for part in line.split():
        tokens.append(part)
    return tokens


def command_name(tokens):
    if not tokens:
        return ""
    return tokens[0].upper()


def is_digit(ch):
    return "0" <= ch <= "9"


def is_alpha(ch):
    return ("a" <= ch <= "z") or ("A" <= ch <= "Z")


def parse_int(tok, lo, hi):
    if not tok:
        return (SYNTAX_STATUS, 0)
    body = tok
    negative = False
    if body[0] == "-":
        negative = True
        body = body[1:]
    if not body or len(body) > MAX_TOKEN_LEN:
        return (SYNTAX_STATUS, 0)
    for ch in body:
        if not is_digit(ch):
            return (SYNTAX_STATUS, 0)
    value = int(body)
    if negative:
        value = -value
    if value < lo or value > hi:
        return (RANGE_STATUS, value)
    return (OK_STATUS, value)


def valid_id(tok):
    if len(tok) < ID_MIN_LEN or len(tok) > ID_MAX_LEN:
        return False
    first = tok[0]
    if not (is_alpha(first) or is_digit(first)):
        return False
    for ch in tok[1:]:
        if not (is_alpha(ch) or is_digit(ch)):
            if ch != "_" and ch != "-" and ch != ".":
                return False
    return True


def parse_ints(tokens, spec):
    values = []
    for index in range(len(spec)):
        status, value = parse_int(tokens[index], spec[index][0], spec[index][1])
        if status != OK_STATUS:
            return (status, None)
        values.append(value)
    return (OK_STATUS, values)


def int_error(status):
    if status == RANGE_STATUS:
        return "ERR RANGE"
    return "ERR ARG"
