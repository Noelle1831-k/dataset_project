"""Line tokenizer and scalar validators shared by all command handlers."""

UID_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_")
NAME_CHARS = UID_CHARS | set(".-")
CHRONO_VALUES = {"early": 0, "neutral": 1, "night": 2}
FIELD_VALUES = {"bed": 1, "wake": 2, "quality": 3, "caffeine": 4, "exercise": 5, "date": 6}
SORT_VALUES = {"date": 0, "dur": 1, "quality": 2, "score": 3}
ORDER_VALUES = {"asc": 0, "desc": 1}

INT_MIN = -100000
INT_MAX = 100000


def tokenize(line):
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def parse_int(text):
    if text is None or text == "":
        return None
    start = 0
    length = len(text)
    sign = 1
    if text[0] == "+" or text[0] == "-":
        if text[0] == "-":
            sign = -1
        start = 1
        if length == 1:
            return None
    index = start
    while index < length:
        ch = text[index]
        if ch < "0" or ch > "9":
            return None
        index += 1
    value = sign * int(text[start:])
    if value < INT_MIN or value > INT_MAX:
        return None
    return value


def valid_chars(text, allowed, low, high):
    if len(text) < low or len(text) > high:
        return False
    for ch in text:
        if ch not in allowed:
            return False
    return True


def parse_uid(text):
    if not valid_chars(text, UID_CHARS, 1, 16):
        return None
    return text


def parse_name(text):
    if not valid_chars(text, NAME_CHARS, 1, 24):
        return None
    return text


def parse_date(text):
    if len(text) != 10 or text[4] != "-" or text[7] != "-":
        return None
    year = parse_int(text[0:4])
    month = parse_int(text[5:7])
    day = parse_int(text[8:10])
    if year is None or month is None or day is None:
        return None
    if year < 1900 or year > 2100:
        return None
    if month < 1 or month > 12:
        return None
    if day < 1 or day > 31:
        return None
    return text


def parse_chrono(text):
    if text in CHRONO_VALUES:
        return CHRONO_VALUES[text]
    return None


def parse_field(text):
    return FIELD_VALUES.get(text)


def parse_sort(text):
    return SORT_VALUES.get(text)


def parse_order(text):
    return ORDER_VALUES.get(text)


def clamp(value, low, high):
    if value < low:
        return low
    if value > high:
        return high
    return value
