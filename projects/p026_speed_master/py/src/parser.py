"""Line tokenizer plus integer and identifier validation helpers."""

ID_MAX_LEN = 16
MAX_CARS = 64
MAX_TRACKS = 32
MAX_LAPS = 1024
INT_LIMIT = 100000000


def tokenize(line):
    text = line.strip()
    if not text:
        return []
    return text.split()


def command_name(tokens):
    if not tokens:
        return None
    return tokens[0].upper()


def is_id_char(ch):
    if "a" <= ch <= "z":
        return True
    if "A" <= ch <= "Z":
        return True
    if "0" <= ch <= "9":
        return True
    return ch == "_"


def is_valid_id(text):
    if text is None or len(text) == 0 or len(text) > ID_MAX_LEN:
        return False
    for ch in text:
        if not is_id_char(ch):
            return False
    return True


def parse_int(text):
    body = text.strip()
    if len(body) == 0:
        return None
    pos = 0
    sign = 1
    if body[0] == "-" or body[0] == "+":
        if body[0] == "-":
            sign = -1
        pos = 1
    if pos >= len(body):
        return None
    value = 0
    while pos < len(body):
        ch = body[pos]
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > INT_LIMIT:
            return None
        pos += 1
    return sign * value


def in_range(value, low, high):
    if value is None:
        return False
    return low <= value <= high


def parse_int_arg(tokens, index, low, high):
    """Return (value, error) where error is None or a protocol error code."""
    if index >= len(tokens):
        return 0, "ERR ARGS"
    value = parse_int(tokens[index])
    if value is None:
        return 0, "ERR ARGS"
    if not in_range(value, low, high):
        return 0, "ERR RANGE"
    return value, None


def parse_id_arg(tokens, index):
    if index >= len(tokens):
        return None, "ERR ARGS"
    raw = tokens[index]
    if not is_valid_id(raw):
        return None, "ERR ARGS"
    return raw, None
