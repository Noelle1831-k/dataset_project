"""Line tokenizer and integer/argument validation helpers."""

def tokenize(line):
    parts = []
    for raw in line.split():
        parts.append(raw)
    return parts


def is_int(text):
    if text is None or text == "":
        return False
    body = text
    if body[0] == "-":
        body = body[1:]
    if body == "":
        return False
    for ch in body:
        if ch < "0" or ch > "9":
            return False
    return True


def to_int(text):
    if not is_int(text):
        return None
    return int(text)


def need(args, count):
    return len(args) >= count


def parse_head(args):
    if len(args) == 0:
        return None
    return args[0].upper()


def parse_positive(text):
    val = to_int(text)
    if val is None or val <= 0:
        return None
    return val


def parse_range(text, low, high):
    val = to_int(text)
    if val is None:
        return None
    if val < low or val > high:
        return None
    return val


def parse_flag(text):
    val = to_int(text)
    if val is None:
        return None
    if val != 0 and val != 1:
        return None
    return val


def valid_name(text):
    if text is None or text == "":
        return False
    for ch in text:
        if ch.isspace():
            return False
    return True


def split_cmd(line):
    tokens = tokenize(line)
    if len(tokens) == 0:
        return None, []
    return tokens[0].upper(), tokens[1:]
