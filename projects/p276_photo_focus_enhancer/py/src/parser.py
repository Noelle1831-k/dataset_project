"""Line tokenization and strict integer/id validation helpers."""

def parse_line(line):
    text = line.strip()
    if not text or text.startswith("#"):
        return None
    parts = text.split()
    return parts[0].upper(), parts[1:]


def parse_int(token):
    if not token:
        return None
    start = 0
    if token[0] == "-":
        if len(token) == 1:
            return None
        start = 1
    for i in range(start, len(token)):
        if token[i] < "0" or token[i] > "9":
            return None
    value = int(token)
    if value < -1000000000 or value > 1000000000:
        return None
    return value


def parse_ints(args, count):
    if len(args) != count:
        return None
    values = []
    for token in args:
        value = parse_int(token)
        if value is None:
            return None
        values.append(value)
    return values


def valid_id(token):
    if len(token) < 1 or len(token) > 16:
        return False
    for ch in token:
        if not (("a" <= ch <= "z") or ("0" <= ch <= "9") or ch == "_"):
            return False
    return True


def in_range(value, low, high):
    return value is not None and low <= value <= high
