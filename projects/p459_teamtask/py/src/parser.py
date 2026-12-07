DIGITS = "0123456789"
STATUSES = ("TODO", "DOING", "REVIEW", "DONE")


def tokenize(line):
    return line.strip().split()


def parse_int(text):
    if not text:
        return None
    body = text
    sign = 1
    if body[0] == "+" or body[0] == "-":
        if body[0] == "-":
            sign = -1
        body = body[1:]
    if not body or len(body) > 9:
        return None
    for ch in body:
        if ch not in DIGITS:
            return None
    return sign * int(body)


def in_range(value, low, high):
    if value is None:
        return False
    if value < low:
        return False
    return value <= high


def parse_status(text):
    upper = text.upper()
    for status in STATUSES:
        if status == upper:
            return status
    return None


def valid_id(text):
    if not text:
        return False
    if len(text) > 12:
        return False
    for ch in text:
        if ch in "_-":
            continue
        if ch not in DIGITS and not ("A" <= ch <= "Z") and not ("a" <= ch <= "z"):
            return False
    return True


def join_title(tokens, start):
    parts = tokens[start:]
    return " ".join(parts)


def split_command(line):
    tokens = tokenize(line)
    if not tokens:
        return None, []
    return tokens[0].upper(), tokens[1:]
