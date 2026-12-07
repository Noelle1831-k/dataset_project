MAX_ABS = 1000000000


def tokenize(line):
    return line.strip().split()


def parse_int(text):
    if not text:
        return None
    start = 1 if text[0] in "+-" else 0
    if start == len(text):
        return None
    for ch in text[start:]:
        if ch < "0" or ch > "9":
            return None
    value = int(text)
    if value < -MAX_ABS or value > MAX_ABS:
        return None
    return value


def parse_numeric_args(tokens, count):
    if len(tokens) != count + 1:
        return None
    values = []
    for token in tokens[1:]:
        value = parse_int(token)
        if value is None:
            return None
        values.append(value)
    return values


def parse_view(tokens):
    if len(tokens) < 2:
        return None
    mode = tokens[1].lower()
    if mode in ("all", "active", "done", "stats"):
        if len(tokens) != 2:
            return None
        return (mode, None)
    if mode == "id":
        if len(tokens) != 3:
            return None
        qid = parse_int(tokens[2])
        if qid is None:
            return None
        return (mode, qid)
    if mode == "rank":
        if len(tokens) != 3:
            return None
        limit = parse_int(tokens[2])
        if limit is None or limit < 1:
            return None
        return (mode, limit)
    return None


def within(value, low, high):
    return value is not None and low <= value <= high
