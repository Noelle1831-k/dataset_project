def parse_line(line):
    tokens = line.strip().split()
    if not tokens:
        return "", []
    return tokens[0].upper(), tokens[1:]


def parse_int(text):
    try:
        return int(text)
    except (TypeError, ValueError):
        return None


def valid_key(text):
    if not text or len(text) > 32:
        return False
    for ch in text:
        if not (ch.isalnum() or ch in "_-"):
            return False
    return True


def score_arg(text):
    value = parse_int(text)
    if value is None:
        return None, "ERR BAD_INT"
    if value < 0 or value > 1000:
        return None, "ERR RANGE"
    return value, None


def text_arg(tokens, start):
    if len(tokens) <= start:
        return "-"
    return " ".join(tokens[start:])
