"""Line tokenizer, integer parsing and validation helpers."""

MAX_ID_LEN = 16
MAX_DIGITS = 9


def tokenize(line):
    tokens = []
    i = 0
    n = len(line)
    while i < n:
        while i < n and line[i].isspace():
            i += 1
        if i >= n:
            break
        start = i
        while i < n and not line[i].isspace():
            i += 1
        tokens.append(line[start:i])
    return tokens


def parse_int(token):
    if not token:
        return None
    body = token[1:] if token[0] in "+-" else token
    if not body or len(body) > MAX_DIGITS:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = int(body)
    return -value if token[0] == "-" else value


def is_ascii_alnum(ch):
    if ("a" <= ch <= "z") or ("A" <= ch <= "Z"):
        return True
    return "0" <= ch <= "9"


def valid_id(token):
    if not token or len(token) > MAX_ID_LEN:
        return False
    head = token[0]
    if not (("a" <= head <= "z") or ("A" <= head <= "Z")):
        return False
    for ch in token[1:]:
        if not (is_ascii_alnum(ch) or ch == "_"):
            return False
    return True


def in_range(value, low, high):
    if value is None:
        return False
    return low <= value <= high


def arity(tokens, expected):
    return len(tokens) == expected
