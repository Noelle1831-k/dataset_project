class ParseError(Exception):
    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    return line.strip().split()


def exact_count(args, count):
    if len(args) != count:
        raise ParseError("ERR SYNTAX")


def parse_int(token, low, high):
    text = token.strip()
    if not text:
        raise ParseError("ERR ARG")
    if text[0] in "+-":
        digits = text[1:]
    else:
        digits = text
    if not digits.isdigit():
        raise ParseError("ERR ARG")
    value = int(text)
    if value < low or value > high:
        raise ParseError("ERR ARG")
    return value


def parse_init(args):
    exact_count(args, 3)
    width = parse_int(args[0], 1, 12)
    height = parse_int(args[1], 1, 12)
    mask = args[2]
    if len(mask) != width * height:
        raise ParseError("ERR ARG")
    for ch in mask:
        if ch != "0" and ch != "1":
            raise ParseError("ERR ARG")
    return width, height, mask


def parse_add(args):
    exact_count(args, 3)
    pid = parse_int(args[0], 1, 999)
    kind = args[1].upper()
    if kind not in ("S", "T", "C"):
        raise ParseError("ERR ARG")
    size = parse_int(args[2], 1, 4)
    return pid, kind, size


def parse_place(args):
    exact_count(args, 3)
    pid = parse_int(args[0], 1, 999)
    x = parse_int(args[1], -50, 50)
    y = parse_int(args[2], -50, 50)
    return pid, x, y


def parse_rotate(args):
    exact_count(args, 1)
    return parse_int(args[0], 1, 999)


def parse_remove(args):
    exact_count(args, 1)
    return parse_int(args[0], 1, 999)


def parse_undo(args):
    if len(args) == 0:
        return 1
    exact_count(args, 1)
    return parse_int(args[0], 1, 99)


def parse_empty(args):
    exact_count(args, 0)
