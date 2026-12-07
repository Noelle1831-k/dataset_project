MIN_ID = 1
MAX_ID = 99999
MAX_HASH = 1000000000
MAX_RISK = 100


def parse_int(token, low, high):
    if token is None or len(token) == 0:
        return None
    start = 0
    sign = 1
    if token[0] == "-" or token[0] == "+":
        if token[0] == "-":
            sign = -1
        start = 1
    if start >= len(token):
        return None
    value = 0
    index = start
    while index < len(token):
        char = token[index]
        if char < "0" or char > "9":
            return None
        value = value * 10 + (ord(char) - 48)
        if value > 1000000000000:
            return None
        index += 1
    value *= sign
    if value < low or value > high:
        return None
    return value


def split_line(line):
    clean = line.strip()
    if len(clean) == 0:
        return []
    return clean.split()


def valid_name(token):
    if token is None or len(token) == 0 or len(token) > 24:
        return False
    for char in token:
        if not (char.isalnum() or char in "._-"):
            return False
    return True


def valid_kind(token):
    return token == "FILE" or token == "APP"


def valid_code(token):
    if token is None or len(token) == 0 or len(token) > 16:
        return False
    for char in token:
        if char < "A" or char > "Z":
            if char < "0" or char > "9":
                if char != "_":
                    return False
    return True
