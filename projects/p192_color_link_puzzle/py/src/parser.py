import re

INT_RE = re.compile(r"^[+-]?\d+$")


def tokenize(raw):
    text = raw.strip()
    if not text:
        return None
    return text.split()


def parse_int(token):
    if not INT_RE.match(token):
        return None
    try:
        return int(token)
    except ValueError:
        return None


def is_color(value):
    return value is not None and 1 <= value <= 9


def fail(code):
    return "ERR " + code


def has_args(tokens, count):
    return len(tokens) - 1 == count


def parse_numbers(tokens, count):
    values = []
    for i in range(1, count + 1):
        value = parse_int(tokens[i])
        if value is None:
            return None
        values.append(value)
    return values
