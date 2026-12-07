MAX_MS = 1000000
MAX_CLIPS = 4096
MAX_HISTORY = 8192
MAX_NUMBER = 1000000000


def tokenize(line):
    return line.split()


def is_ascii_alnum(ch):
    return ("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9")


def valid_token(value, max_length):
    if len(value) == 0 or len(value) > max_length:
        return False
    index = 0
    while index < len(value):
        ch = value[index]
        if not is_ascii_alnum(ch) and ch not in "._-:":
            return False
        index += 1
    return True


def parse_int(text):
    if text is None or len(text) == 0:
        return None
    sign = 1
    index = 0
    if text[0] == "+" or text[0] == "-":
        if text[0] == "-":
            sign = -1
        index = 1
    if index >= len(text):
        return None
    value = 0
    while index < len(text):
        ch = text[index]
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > MAX_NUMBER:
            return None
        index += 1
    return sign * value


def in_range(value, low, high):
    return value is not None and value >= low and value <= high


def command_name(token):
    return token.upper()
