"""Token validation helpers shared by the doodle command router."""


def parse_int(token, minimum, maximum):
    if token is None:
        return None
    text = token.strip()
    if not text:
        return None
    sign = 1
    index = 0
    if text[0] == "+":
        index = 1
    elif text[0] == "-":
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
        if value > 100000000:
            return None
        index += 1
    value *= sign
    if value < minimum or value > maximum:
        return None
    return value


def parse_color(token):
    if token is None or len(token) != 7 or token[0] != "#":
        return None
    value = 0
    index = 1
    while index < 7:
        ch = token[index].upper()
        if "0" <= ch <= "9":
            digit = ord(ch) - 48
        elif "A" <= ch <= "F":
            digit = ord(ch) - 55
        else:
            return None
        value = value * 16 + digit
        index += 1
    return value


def color_text(value):
    digits = "0123456789ABCDEF"
    result = "#"
    shift = 20
    while shift >= 0:
        result += digits[(value >> shift) & 15]
        shift -= 4
    return result
