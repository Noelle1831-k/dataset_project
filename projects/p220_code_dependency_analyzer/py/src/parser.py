"""Line tokenizer plus strict scalar parsers shared by the CLI routers."""

MAX_ID = 1000000000
MAX_LOC = 10000000
KINDS = ("module", "class", "function")


def tokenize(line):
    tokens = []
    for chunk in line.split():
        tokens.append(chunk)
    return tokens


def parse_int(text):
    """Parse an optionally signed decimal integer, or None on any syntax slip."""
    if text is None or text == "":
        return None
    if len(text) > 1 and (text[0] == "+" or text[0] == "-"):
        sign = -1 if text[0] == "-" else 1
        body = text[1:]
    else:
        sign = 1
        body = text
    if body == "":
        return None
    total = 0
    for ch in body:
        if ch < "0" or ch > "9":
            return None
        total = total * 10 + (ord(ch) - 48)
        if total > 10000000000:
            return None
    return sign * total


def parse_positive(text, limit=MAX_ID):
    value = parse_int(text)
    if value is None or value < 1 or value > limit:
        return None
    return value


def parse_loc(text):
    value = parse_int(text)
    if value is None or value < 0 or value > MAX_LOC:
        return None
    return value


def parse_kind(text):
    for kind in KINDS:
        if text == kind:
            return kind
    return None


def valid_char(ch):
    if "a" <= ch <= "z" or "A" <= ch <= "Z" or "0" <= ch <= "9":
        return True
    if ch == "_" or ch == "." or ch == "-":
        return True
    return False


def is_name(text):
    if text is None or len(text) < 1 or len(text) > 32:
        return False
    for ch in text:
        if not valid_char(ch):
            return False
    return True


def parse_count(text, limit):
    value = parse_int(text)
    if value is None or value < 1 or value > limit:
        return None
    return value
