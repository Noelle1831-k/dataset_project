"""Token, identifier and signed-integer parsing helpers."""

def split_tokens(line):
    stripped = line.strip()
    if stripped == "":
        return []
    return stripped.split()


def valid_id(text):
    if text is None:
        return False
    if len(text) < 1 or len(text) > 24:
        return False
    for ch in text:
        if "a" <= ch <= "z":
            continue
        if "A" <= ch <= "Z":
            continue
        if "0" <= ch <= "9":
            continue
        if ch == "_" or ch == "-":
            continue
        return False
    return True


def parse_int(text):
    if text is None or text == "":
        return None
    start = 0
    if text[0] == "+" or text[0] == "-":
        start = 1
    if start >= len(text):
        return None
    pos = start
    while pos < len(text):
        ch = text[pos]
        if ch < "0" or ch > "9":
            return None
        pos += 1
    return int(text)


def in_range(value, low, high):
    if value is None:
        return False
    return low <= value <= high


def is_quit(tokens):
    return len(tokens) == 1 and tokens[0] == "QUIT"
