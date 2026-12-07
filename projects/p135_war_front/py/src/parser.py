"""Line tokenizer and strict integer / argument validation helpers."""


def tokenize(line):
    parts = line.strip().split()
    if not parts:
        return []
    return parts


def parse_int(text):
    """Strict signed decimal parser: optional sign followed by digits only."""
    if text is None or text == "":
        return None
    body = text
    sign = 1
    if body[0] == "+" or body[0] == "-":
        if body[0] == "-":
            sign = -1
        body = body[1:]
    if body == "":
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = sign * int(body)
    if value < -1000000000 or value > 1000000000:
        return None
    return value


def parse_args(tokens, count):
    """Return a list of integers, or None when arity/type validation fails."""
    if len(tokens) != count + 1:
        return None
    values = []
    for idx in range(1, count + 1):
        parsed = parse_int(tokens[idx])
        if parsed is None:
            return None
        values.append(parsed)
    return values


def in_range(value, low, high):
    if value is None:
        return False
    return low <= value <= high


def valid_sector(sid, sector_count):
    if not in_range(sid, 1, sector_count):
        return False
    return True


def clamp(value, low, high):
    if value < low:
        return low
    if value > high:
        return high
    return value
