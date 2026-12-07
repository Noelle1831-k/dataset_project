"""Token decoding and syntax validation for the command protocol."""


def split_tokens(line):
    return line.strip().split()


def parse_args(tokens):
    args = {}
    for token in tokens:
        if "=" not in token:
            return None
        parts = token.split("=")
        if len(parts) != 2:
            return None
        key, value = parts
        if not key or not value or not key.islower():
            return None
        if key in args:
            return None
        args[key] = value
    return args


def parse_int(value):
    if value is None or not value:
        return None
    start = 1 if value[0] == "-" else 0
    if start == len(value):
        return None
    digits = value[start:]
    if not digits.isdigit() or len(digits) > 9:
        return None
    return int(value)


def exact_keys(args, required):
    if args is None:
        return False
    return set(args.keys()) == set(required)


def int_key(args, key):
    value = parse_int(args.get(key))
    return value


def command_of(tokens):
    if not tokens:
        return None
    return tokens[0].upper()
