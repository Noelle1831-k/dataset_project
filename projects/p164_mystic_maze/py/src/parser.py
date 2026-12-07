"""Line tokenizer, strict integer parsing and command argument helpers."""

ITEMS = ("HEAL", "BLADE", "WARD")
MAX_CHAMBERS = 64
MAX_HEROES = 8
MAX_HISTORY = 64
INT_CAP = 1000000000


def split_tokens(line):
    return line.split()


def parse_int(text):
    if text is None or text == "":
        return None
    sign = 1
    body = text
    if body[0] == "-":
        sign = -1
        body = body[1:]
    elif body[0] == "+":
        body = body[1:]
    if body == "":
        return None
    value = 0
    for ch in body:
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > INT_CAP:
            return None
    return sign * value


def parse_command(tokens):
    if not tokens:
        return None
    name = tokens[0].upper()
    if name == "":
        return None
    return name, tokens[1:]


def arity_ok(args, expected):
    if len(args) != expected:
        return False
    for arg in args:
        if arg == "":
            return False
    return True


def int_arg(args, index):
    if index < 0 or index >= len(args):
        return None
    return parse_int(args[index])


def item_index(text):
    upper = text.upper()
    for idx in range(len(ITEMS)):
        if ITEMS[idx] == upper:
            return idx
    return None


def item_name(index):
    if index < 0 or index >= len(ITEMS):
        return "NONE"
    return ITEMS[index]
