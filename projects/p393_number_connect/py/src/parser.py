import re

INT_RE = re.compile(r"^[+-]?[0-9]+$")
INT_LIMIT = 1000000


def parse_int(token):
    if not INT_RE.match(token):
        return None
    try:
        value = int(token, 10)
    except ValueError:
        return None
    if value < -INT_LIMIT or value > INT_LIMIT:
        return None
    return value


def tokenize(line):
    text = line.strip()
    if text == "":
        return []
    return text.split()


def parse_init(parts):
    if len(parts) != 4:
        return None
    rows = parse_int(parts[1])
    cols = parse_int(parts[2])
    target = parse_int(parts[3])
    if rows is None or cols is None or target is None:
        return None
    return (rows, cols, target)


def parse_set(parts):
    if len(parts) != 4:
        return None
    r = parse_int(parts[1])
    c = parse_int(parts[2])
    value = parse_int(parts[3])
    if r is None or c is None or value is None:
        return None
    return (r, c, value)


def parse_step(parts):
    if len(parts) != 3:
        return None
    r = parse_int(parts[1])
    c = parse_int(parts[2])
    if r is None or c is None:
        return None
    return (r, c)


def parse_query(parts):
    if len(parts) != 5:
        return None
    values = []
    for index in range(1, 5):
        value = parse_int(parts[index])
        if value is None:
            return None
        values.append(value)
    return tuple(values)


def parse_top(parts):
    if len(parts) != 2:
        return None
    k = parse_int(parts[1])
    if k is None:
        return None
    return k
