"""Tokenizing and primitive validation helpers for the MenuExpress engine."""

MAX_INT = 2147483647

ID_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_")
NAME_CHARS = ID_CHARS | set("-")
TAG_CHARS = set("abcdefghijklmnopqrstuvwxyz0123456789_")


def split_tokens(line):
    out = []
    cur = ""
    for ch in line:
        if ch == " " or ch == "\t" or ch == "\r" or ch == "\n":
            if cur != "":
                out.append(cur)
                cur = ""
        else:
            cur = cur + ch
    if cur != "":
        out.append(cur)
    return out


def parse_int(text):
    if len(text) == 0:
        return None
    body = text
    sign = 1
    if body[0] == "-":
        sign = -1
        body = body[1:]
    elif body[0] == "+":
        return None
    if len(body) == 0 or len(body) > 10:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = sign * int(body)
    if value < -MAX_INT or value > MAX_INT:
        return None
    return value


def in_charset(text, allowed, low, high):
    size = len(text)
    if size < low or size > high:
        return False
    for ch in text:
        if ch not in allowed:
            return False
    return True


def valid_id(text):
    return in_charset(text, ID_CHARS, 1, 12)


def valid_name(text):
    return in_charset(text, NAME_CHARS, 1, 16)


def valid_tag(text):
    return in_charset(text, TAG_CHARS, 1, 10)


def valid_mode(text):
    return text == "delivery" or text == "pickup"
