"""Tokenizer and validation helpers for the error logger line protocol."""

SEV_WEIGHTS = {"low": 10, "med": 25, "high": 50, "crit": 100}
SEV_NAMES = {10: "low", 25: "med", 50: "high", 100: "crit"}


def split_tokens(line):
    return line.split()


def is_digits(text):
    if len(text) == 0:
        return False
    for ch in text:
        if ch < "0" or ch > "9":
            return False
    return True


def parse_int(token):
    if token is None or token == "":
        return None
    sign = 1
    body = token
    if token[0] == "-" or token[0] == "+":
        sign = -1 if token[0] == "-" else 1
        body = token[1:]
    if not is_digits(body):
        return None
    value = sign * int(body)
    return value


def parse_pos_id(token):
    value = parse_int(token)
    if value is None or value < 1 or value > 2147483647:
        return None
    return value


def valid_slug(token, maxlen):
    if token is None:
        return False
    if len(token) < 1 or len(token) > maxlen:
        return False
    for ch in token:
        if "a" <= ch <= "z":
            continue
        if "0" <= ch <= "9":
            continue
        if ch == "_" or ch == "-":
            continue
        return False
    return True


def severity_weight(token):
    if token is None:
        return -1
    return SEV_WEIGHTS.get(token, -1)


def severity_name(weight):
    return SEV_NAMES.get(weight, "low")


def parse_message(tokens, start):
    if len(tokens) <= start:
        return None
    joined = " ".join(tokens[start:])
    if len(joined) < 1 or len(joined) > 200:
        return None
    for ch in joined:
        if ord(ch) < 32 or ord(ch) > 126:
            return None
    return joined


def valid_status(token):
    if token == "open" or token == "resolved":
        return True
    return False


def valid_tag(token):
    if not valid_slug(token, 16):
        return False
    return True
