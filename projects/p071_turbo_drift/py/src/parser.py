"""Line tokenizer and strict scalar validators."""


def tokenize(line):
    return line.split()


def parse_int(token):
    if not token:
        return None
    start = 0
    if token[0] == "-":
        start = 1
    if start == len(token):
        return None
    for ch in token[start:]:
        if ch < "0" or ch > "9":
            return None
    return int(token)


def valid_id(token):
    if len(token) < 1 or len(token) > 8:
        return False
    for ch in token:
        if not (("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9")):
            return False
    return True


def in_range(value, low, high):
    return value is not None and low <= value <= high


def parse_range(tokens):
    if len(tokens) != 3:
        return None
    low = parse_int(tokens[1])
    high = parse_int(tokens[2])
    if low is None or high is None or low < 0 or high > 1000000 or low > high:
        return None
    return low, high
