"""Line protocol tokenizer and strict integer parsing helpers."""

INT_MIN = -2147483648
INT_MAX = 2147483647


def tokenize(line):
    """Split a raw input line on any run of whitespace."""
    return line.split()


def parse_int(token):
    """Parse a strict base-10 integer inside the signed 32-bit range."""
    if token is None:
        return None
    size = len(token)
    if size == 0:
        return None
    start = 0
    sign = 1
    first = token[0]
    if first == "-":
        sign = -1
        start = 1
    elif first == "+":
        start = 1
    if start == size:
        return None
    value = 0
    for i in range(start, size):
        ch = token[i]
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > INT_MAX:
            return None
    value = sign * value
    if value < INT_MIN:
        return None
    return value


def int_args(args, count):
    """Return a list of parsed integers, or None on arity/format failure."""
    if len(args) != count:
        return None
    values = []
    for token in args:
        value = parse_int(token)
        if value is None:
            return None
        values.append(value)
    return values
