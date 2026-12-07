KINDS = ("HOUSE", "TEMPLE", "MARKET")
LIMITS = {"MAX_ARG": 1000000, "MAX_WORKERS": 99, "MAX_LEVEL": 5, "MAX_STEP": 100}


def tokenize_line(line):
    text = line.strip()
    if not text:
        return []
    return text.split()


def parse_int(token):
    if token is None or token == "":
        return None
    body = token
    if body[0] == "-" or body[0] == "+":
        body = body[1:]
    if body == "":
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = int(token, 10)
    return value


def parse_uint(token, low, high):
    value = parse_int(token)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def valid_kind(token):
    if token is None:
        return None
    upper = token.upper()
    if upper in KINDS:
        return upper
    return None


def require_args(tokens, count):
    if len(tokens) != count:
        return False
    return True


def arg_or_error(tokens, index, low, high):
    if index >= len(tokens):
        return (None, "ERR BAD_ARGS")
    value = parse_uint(tokens[index], low, high)
    if value is None:
        return (None, "ERR BAD_NUM")
    return (value, None)
