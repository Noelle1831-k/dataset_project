"""Token scanning and strict integer parsing for the RSVP protocol."""

STATUS_VALUES = ("YES", "NO", "MAYBE", "PENDING")
DIGIT_LIMIT = 1000000000000


def tokenize(line):
    return line.split()


def is_name_token(text, limit):
    if len(text) == 0 or len(text) > limit:
        return False
    count = 0
    for ch in text:
        low = ch >= "a" and ch <= "z"
        up = ch >= "A" and ch <= "Z"
        dig = ch >= "0" and ch <= "9"
        if low or up or dig or ch == "_":
            count += 1
        else:
            return False
    return count > 0


def digit_count(text, start):
    k = start
    while k < len(text):
        ch = text[k]
        if ch < "0" or ch > "9":
            break
        k += 1
    return k - start


def parse_int(text, low, high):
    if len(text) == 0 or len(text) > 14:
        return None
    start = 0
    negative = False
    if text[0] == "-":
        negative = True
        start = 1
    if start >= len(text):
        return None
    digits = digit_count(text, start)
    if digits != len(text) - start:
        return None
    value = 0
    index = start
    while index < len(text):
        value = value * 10 + (ord(text[index]) - 48)
        if value > DIGIT_LIMIT:
            return None
        index += 1
    if negative:
        value = -value
    if value < low or value > high:
        return None
    return value


def parse_status(text, allow_pending):
    for item in STATUS_VALUES:
        if item == text:
            if item == "PENDING" and not allow_pending:
                return None
            return item
    return None


def exact_arity(parts, expected):
    return len(parts) == expected


def status_index(name):
    index = 0
    while index < len(STATUS_VALUES):
        if STATUS_VALUES[index] == name:
            return index
        index += 1
    return -1
