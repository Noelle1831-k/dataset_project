def clean_line(line):
    return line.strip()


def split_tokens(line):
    return line.split()


def parse_int(text):
    if not text:
        return None
    i = 0
    sign = 1
    if text[0] == "+" or text[0] == "-":
        sign = -1 if text[0] == "-" else 1
        i = 1
    if i >= len(text):
        return None
    value = 0
    while i < len(text):
        ch = text[i]
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > 1000000:
            return None
        i += 1
    return sign * value


def in_range(value, low, high):
    return value is not None and low <= value <= high


def valid_id(text):
    if len(text) < 1 or len(text) > 16:
        return False
    for ch in text:
        if not (ch.isalnum() or ch == "_"):
            return False
    return True


def valid_name(text):
    if len(text) < 1 or len(text) > 24:
        return False
    for ch in text:
        if not (ch.isalnum() or ch == "_" or ch == "-"):
            return False
    return True


def hex_value(ch):
    if "0" <= ch <= "9":
        return ord(ch) - 48
    if "a" <= ch <= "f":
        return ord(ch) - 87
    if "A" <= ch <= "F":
        return ord(ch) - 55
    return -1


def parse_hex(text):
    if len(text) != 7 or text[0] != "#":
        return None
    parts = []
    i = 1
    while i < 7:
        hi = hex_value(text[i])
        lo = hex_value(text[i + 1])
        if hi < 0 or lo < 0:
            return None
        parts.append(hi * 16 + lo)
        i += 2
    return (parts[0], parts[1], parts[2])


def format_hex(r, g, b):
    return "#" + format(r, "02X") + format(g, "02X") + format(b, "02X")
