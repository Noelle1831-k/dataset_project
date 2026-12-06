"""Line tokenisation and scalar parsing helpers for the palette engine."""

MAX_ID_LEN = 16
HEX_DIGITS = "0123456789abcdef"


def tokenize(line):
    return line.split()


def split_command(line):
    tokens = tokenize(line)
    if not tokens:
        return None, []
    return tokens[0].upper(), tokens[1:]


def parse_int(tok):
    if tok is None:
        return None
    if len(tok) == 0:
        return None
    start = 0
    if tok[0] == "-":
        start = 1
        if len(tok) == 1:
            return None
    for i in range(start, len(tok)):
        ch = tok[i]
        if ch < "0" or ch > "9":
            return None
    return int(tok)


def parse_scalar(tok, lo, hi):
    value = parse_int(tok)
    if value is None:
        return None
    if value < lo or value > hi:
        return None
    return value


def parse_id(tok):
    if tok is None:
        return None
    size = len(tok)
    if size < 1 or size > MAX_ID_LEN:
        return None
    for i in range(size):
        ch = tok[i]
        if "a" <= ch <= "z":
            continue
        if "A" <= ch <= "Z":
            continue
        if "0" <= ch <= "9":
            continue
        if ch == "_":
            continue
        return None
    return tok


def parse_hex(tok):
    if tok is None:
        return None
    body = tok
    if len(body) > 0 and body[0] == "#":
        body = body[1:]
    if len(body) != 6:
        return None
    packed = 0
    for i in range(6):
        ch = body[i].lower()
        pos = HEX_DIGITS.find(ch)
        if pos < 0:
            return None
        packed = packed * 16 + pos
    return packed


def hex_text(packed):
    digits = []
    value = packed
    for _ in range(6):
        digits.append(HEX_DIGITS[value % 16].upper())
        value //= 16
    digits.reverse()
    return "#" + "".join(digits)


def channel(packed, shift):
    return (packed >> shift) & 0xFF


def pack_color(red, green, blue):
    return red * 65536 + green * 256 + blue
