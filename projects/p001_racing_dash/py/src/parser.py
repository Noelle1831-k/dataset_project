"""Line tokenizer and integer validation helpers for Racing Dash."""


class DashError(Exception):
    def __init__(self, code):
        Exception.__init__(self, code)
        self.code = code


def tokenize(line):
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def is_int_token(token):
    if not token:
        return False
    body = token[1:] if token[0] in "+-" else token
    if not body:
        return False
    for ch in body:
        if ch < "0" or ch > "9":
            return False
    return True


def parse_int(token):
    if not is_int_token(token):
        raise DashError("ERR SYNTAX")
    return int(token)


def in_range(value, lo, hi):
    return value >= lo and value <= hi


def parse_ranged(token, lo, hi):
    value = parse_int(token)
    if not in_range(value, lo, hi):
        raise DashError("ERR RANGE")
    return value


def need_args(args, count):
    if len(args) < count:
        raise DashError("ERR ARG")
    if len(args) > count:
        raise DashError("ERR ARG")


def read_command(args):
    if not args:
        raise DashError("ERR SYNTAX")
    return args[0]


def parse_tail(args):
    return args[1:]
