MAX_DIM = 64
MAX_IMAGES = 64
MAX_ID_LEN = 16


def tokenize(line):
    """Split a protocol line on arbitrary ASCII whitespace."""
    return line.split()


def parse_int(token):
    """Parse a strict signed decimal integer without exceptions."""
    if token is None or len(token) == 0:
        return None
    start = 0
    if token[0] == "+" or token[0] == "-":
        start = 1
        if start == len(token):
            return None
    for i in range(start, len(token)):
        ch = token[i]
        if ch < "0" or ch > "9":
            return None
    value = 0
    for i in range(start, len(token)):
        value = value * 10 + (ord(token[i]) - 48)
    if token[0] == "-":
        value = -value
    return value


def valid_id(value):
    """Validate a portable image identifier."""
    if value is None or len(value) == 0 or len(value) > MAX_ID_LEN:
        return False
    if value == "ALL":
        return False
    for ch in value:
        if not (ch.isascii() and (ch.isalnum() or ch == "_" or ch == "-")):
            return False
    return True


def parse_args(tokens, count):
    """Return parsed integer arguments or None when the shape is wrong."""
    if len(tokens) != count:
        return None
    values = []
    for token in tokens:
        number = parse_int(token)
        if number is None:
            return None
        values.append(number)
    return values
