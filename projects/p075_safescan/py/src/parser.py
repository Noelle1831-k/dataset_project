"""Line tokenizing plus strict integer and keyword parsing for SafeScan."""

KINDS = ("FILE", "APP", "SYS")
HEX_DIGITS = "0123456789abcdef"
ID_MAX = 9999


def split_tokens(line):
    text = line.strip()
    if not text:
        return []
    tokens = []
    i = 0
    n = len(text)
    while i < n:
        while i < n and text[i].isspace():
            i += 1
        start = i
        while i < n and not text[i].isspace():
            i += 1
        if i > start:
            tokens.append(text[start:i])
    return tokens


def parse_int(token):
    if not token:
        return (False, 0)
    body = token[1:] if token[0] in "+-" else token
    if not body:
        return (False, 0)
    for ch in body:
        if ch < "0" or ch > "9":
            return (False, 0)
    value = int(body)
    if token[0] == "-":
        value = -value
    return (True, value)


def parse_uint(token, low, high):
    ok, value = parse_int(token)
    if not ok:
        return (False, 0)
    if value < low or value > high:
        return (False, 0)
    return (True, value)


def parse_bounded(token, low, high):
    ok, value = parse_int(token)
    if not ok:
        return ("syntax", 0)
    if value < low or value > high:
        return ("range", 0)
    return ("ok", value)


def normalize_kind(token):
    kind = token.upper()
    for known in KINDS:
        if kind == known:
            return known
    return ""


def normalize_hash(token):
    text = token.lower()
    if len(text) < 4 or len(text) > 16:
        return ""
    for ch in text:
        if ch not in HEX_DIGITS:
            return ""
    return text


def has_arity(tokens, expected):
    return len(tokens) == expected
