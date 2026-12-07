"""Line tokenizing plus strict integer and identifier validation."""

MAX_MAGNITUDE = 1000000000000000


def tokenize(line):
    tokens = []
    current = []
    for ch in line:
        if ch == " " or ch == "\t" or ch == "\r" or ch == "\n":
            if current:
                tokens.append("".join(current))
                current = []
        else:
            current.append(ch)
    if current:
        tokens.append("".join(current))
    return tokens


def parse_int(text):
    if not text:
        return None
    if len(text) > 24:
        return None
    digits_at = 0
    if text[0] == "-":
        digits_at = 1
    if digits_at >= len(text):
        return None
    pos = digits_at
    while pos < len(text):
        ch = text[pos]
        if ch < "0" or ch > "9":
            return None
        pos += 1
    value = 0
    pos = digits_at
    while pos < len(text):
        value = value * 10 + (ord(text[pos]) - 48)
        pos += 1
    if value > MAX_MAGNITUDE:
        return None
    if digits_at == 1:
        value = -value
    return value


def in_range(value, low, high):
    if value is None:
        return False
    if value < low:
        return False
    if value > high:
        return False
    return True


def valid_id(text):
    if not text:
        return False
    if len(text) > 16:
        return False
    for ch in text:
        letter = ("a" <= ch <= "z") or ("A" <= ch <= "Z")
        digit = "0" <= ch <= "9"
        if not (letter or digit):
            return False
    return True


def parse_args(line, arity):
    tokens = tokenize(line)
    if len(tokens) != arity + 1:
        return None
    return tokens[1:]
