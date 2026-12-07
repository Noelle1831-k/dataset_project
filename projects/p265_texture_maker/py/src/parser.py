"""Line tokenizer plus strict integer / range validation helpers."""

KNOWN_COMMANDS = (
    "NEW", "SET", "RECT", "NOISE", "BLEND", "UNDO", "STAT", "RANK", "STATS",
)

VALUE_MIN = 0
VALUE_MAX = 255
MAX_DIM = 64


def is_blank(line):
    return len(line.strip()) == 0


def tokenize(line):
    return line.strip().split()


def to_int(tok):
    if tok is None or len(tok) == 0:
        return None
    index = 0
    sign = 1
    if tok[0] == "-" or tok[0] == "+":
        if tok[0] == "-":
            sign = -1
        index = 1
        if index >= len(tok):
            return None
    digits = 0
    value = 0
    while index < len(tok):
        ch = tok[index]
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        digits += 1
        index += 1
        if value > 1000000000:
            return None
    if digits == 0:
        return None
    return sign * value


def int_arg(args, position):
    if position >= len(args):
        return None
    return to_int(args[position])


def in_range(value, low, high):
    if value is None:
        return False
    return low <= value <= high


def valid_value(value):
    return in_range(value, VALUE_MIN, VALUE_MAX)


def valid_coord(value, limit):
    return in_range(value, 0, limit - 1)


def valid_dim(value):
    return in_range(value, 1, MAX_DIM)


def is_known(token):
    return token in KNOWN_COMMANDS
