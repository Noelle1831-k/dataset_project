"""Line tokenizer and strict scalar parsers for the Animation Creator CLI."""

LOWER = "abcdefghijklmnopqrstuvwxyz"
DIGITS = "0123456789"
NAME_EXTRA = "_-"
KINDS = ("char", "prop", "scene", "fx")
EASES = ("linear", "easein", "easeout")


def tokenize(line):
    return line.split()


def is_digit_token(tok):
    body = tok
    if body[:1] == "-" or body[:1] == "+":
        body = body[1:]
    if body == "":
        return False
    for ch in body:
        if ch not in DIGITS:
            return False
    return True


def parse_int(tok, lo, hi):
    if not is_digit_token(tok):
        return None
    value = int(tok)
    if value < lo or value > hi:
        return None
    return value


def parse_id(tok):
    return parse_int(tok, 1, 9999)


def parse_frame(tok):
    return parse_int(tok, 0, 100000)


def parse_coord(tok):
    return parse_int(tok, -1000000, 1000000)


def valid_name(tok):
    if tok == "" or len(tok) > 24:
        return False
    head = tok[0]
    if head not in LOWER:
        return False
    for ch in tok[1:]:
        if ch not in LOWER and ch not in DIGITS and ch not in NAME_EXTRA:
            return False
    return True


def kind_code(tok):
    for i in range(len(KINDS)):
        if KINDS[i] == tok:
            return i
    return -1


def ease_code(tok):
    for i in range(len(EASES)):
        if EASES[i] == tok:
            return i
    return -1


def trunc_div(num, den):
    if num >= 0:
        return num // den
    return -((-num) // den)
