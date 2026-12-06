"""Token, identifier, and integer parsing helpers."""

INT_LIMIT = 2147483647


def split_fields(line):
    return line.strip().split()


def normalize_token(raw):
    chars = []
    for ch in raw.lower():
        if "a" <= ch <= "z" or "0" <= ch <= "9" or ch == "'":
            chars.append(ch)
    return "".join(chars)


def normalize_words(parts):
    words = []
    for part in parts:
        token = normalize_token(part)
        if token:
            words.append(token)
    return words


def join_words(words):
    return " ".join(words)


def parse_int(token):
    if not token:
        return None
    start = 0
    if token[0] in ("+", "-"):
        start = 1
    if start >= len(token):
        return None
    total = 0
    for ch in token[start:]:
        if not ("0" <= ch <= "9"):
            return None
        total = total * 10 + (ord(ch) - 48)
        if total > INT_LIMIT:
            return None
    if token[0] == "-":
        total = -total
    return total


def positive_int(token):
    value = parse_int(token)
    if value is None or value <= 0:
        return None
    return value


def valid_id(value):
    if len(value) == 0 or len(value) > 24:
        return False
    for ch in value:
        if not ("a" <= ch <= "z" or "A" <= ch <= "Z" or "0" <= ch <= "9" or ch in "_-"):
            return False
    return True


def parse_command(line):
    fields = split_fields(line)
    if not fields:
        return "", []
    return fields[0].upper(), fields[1:]
