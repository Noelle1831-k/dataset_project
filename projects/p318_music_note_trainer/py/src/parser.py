"""Token and integer parsing helpers for the note trainer."""


def tokenize(line):
    return line.strip().split()


def parse_int(token):
    if not token:
        return None
    start = 0
    if token[0] in "+-":
        start = 1
    if start == len(token):
        return None
    for ch in token[start:]:
        if ch < "0" or ch > "9":
            return None
    return int(token)


def in_range(value, low, high):
    if value is None:
        return False
    return low <= value <= high


def split_command(line):
    parts = tokenize(line)
    if not parts:
        return None, []
    return parts[0], parts[1:]


def parse_ints(tokens):
    values = []
    for token in tokens:
        value = parse_int(token)
        if value is None:
            return None
        values.append(value)
    return values
