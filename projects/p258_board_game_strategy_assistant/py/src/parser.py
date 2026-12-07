import re


def parse_command(line):
    tokens = line.strip().split()
    if not tokens:
        return None, []
    return tokens[0].upper(), tokens[1:]


def parse_int(token, low, high):
    if not isinstance(token, str):
        return None
    if re.fullmatch(r"[+-]?\d+", token) is None:
        return None
    value = int(token)
    if value < low or value > high:
        return None
    return value


def parse_pair(args, low_a, high_a, low_b, high_b):
    if len(args) != 2:
        return None
    first = parse_int(args[0], low_a, high_a)
    second = parse_int(args[1], low_b, high_b)
    if first is None or second is None:
        return None
    return first, second


def parse_single(args, low, high):
    if len(args) != 1:
        return None
    return parse_int(args[0], low, high)


def has_no_args(args):
    return len(args) == 0
