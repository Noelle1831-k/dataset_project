"""Line tokenizer and strict lexical validators for the visualizer CLI."""

DOMAINS = ("ATOM", "ECO", "CHEM", "ASTRO")
ID_MAX_LEN = 24
TAG_MAX_COUNT = 8
TITLE_MAX_LEN = 20


def tokenize(line):
    raw = line.strip()
    if raw == "" or raw.startswith("#"):
        return []
    tokens = []
    for part in raw.split():
        if part == "|":
            continue
        tokens.append(part)
    return tokens


def parse_int(token):
    if token is None or token == "":
        return None
    sign = 1
    body = token
    if body[0] == "+":
        body = body[1:]
    elif body[0] == "-":
        sign = -1
        body = body[1:]
    if body == "":
        return None
    value = 0
    for ch in body:
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > 1000000000000000:
            return None
    return sign * value


def is_word(token, max_len):
    if token is None:
        return False
    if len(token) < 1 or len(token) > max_len:
        return False
    for ch in token:
        if ch.isalnum() or ch == "_" or ch == "-":
            continue
        return False
    return True


def is_valid_id(token):
    return is_word(token, ID_MAX_LEN)


def normalize_domain(token):
    if token is None:
        return None
    upper = token.upper()
    if upper in DOMAINS:
        return upper
    return None


def split_tags(token):
    if token == "-":
        return []
    if token is None or token == "":
        return None
    parts = token.split(",")
    if len(parts) > TAG_MAX_COUNT:
        return None
    seen = set()
    tags = []
    for part in parts:
        if not is_word(part, ID_MAX_LEN):
            return None
        if part in seen:
            continue
        seen.add(part)
        tags.append(part)
    return tags


def int_in_range(token, low, high):
    value = parse_int(token)
    if value is None:
        return None, "BAD_NUM"
    if value < low or value > high:
        return None, "BAD_RANGE"
    return value, None
