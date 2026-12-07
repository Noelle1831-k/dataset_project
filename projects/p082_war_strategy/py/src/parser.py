import re

INT_PATTERN = re.compile(r"^-?[0-9]+$")
MAX_ABS = 1000000000


def tokenize(line):
    return line.strip().split()


def parse_int(token):
    if not INT_PATTERN.match(token):
        return None
    value = int(token)
    if value > MAX_ABS or value < -MAX_ABS:
        return None
    return value


def in_range(value, low, high):
    if value is None:
        return False
    return low <= value <= high


def exact_args(tokens, count):
    if len(tokens) != count + 1:
        return None
    values = []
    for index in range(1, count + 1):
        number = parse_int(tokens[index])
        if number is None:
            return None
        values.append(number)
    return values


def error(code):
    return "ERR " + code


def ok(*parts):
    return "OK " + " ".join(str(part) for part in parts)


def arg_numbers(tokens, count):
    if len(tokens) != count + 1:
        return None, "BAD_ARGC"
    values = []
    for index in range(1, count + 1):
        number = parse_int(tokens[index])
        if number is None:
            return None, "BAD_INT"
        values.append(number)
    return values, None
