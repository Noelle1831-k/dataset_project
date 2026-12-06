"""Line tokenizer plus strict ASCII identifier and integer parsing helpers."""

ID_MAX = 15
INT_MAX = 1000000000


BLANKS = " \t\r\n\v\f"


def tokenize(line):
    tokens = []
    current = ""
    for ch in line:
        if ch in BLANKS:
            if len(current) > 0:
                tokens.append(current)
                current = ""
        else:
            current += ch
    if len(current) > 0:
        tokens.append(current)
    return tokens


def _is_alpha(ch):
    return ("a" <= ch <= "z") or ("A" <= ch <= "Z")


def is_identifier(text):
    if text is None or len(text) == 0 or len(text) > ID_MAX:
        return False
    for ch in text:
        if _is_alpha(ch) or ("0" <= ch <= "9") or ch == "_" or ch == "-":
            continue
        return False
    return True


def parse_int(text):
    if text is None or len(text) == 0:
        return None
    pos = 0
    sign = 1
    if text[0] == "+" or text[0] == "-":
        sign = -1 if text[0] == "-" else 1
        pos = 1
    if pos >= len(text):
        return None
    value = 0
    while pos < len(text):
        ch = text[pos]
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > INT_MAX:
            return None
        pos += 1
    return sign * value


def parse_ranged(text, low, high):
    value = parse_int(text)
    if value is None or value < low or value > high:
        return None
    return value


def parse_positive(text, high):
    value = parse_int(text)
    if value is None or value < 1 or value > high:
        return None
    return value


def command_of(tokens):
    if len(tokens) == 0:
        return ""
    return tokens[0].upper()
