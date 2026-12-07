import re

ID_RE = re.compile(r"^[A-Za-z][A-Za-z0-9_-]{0,23}$")
NUM_RE = re.compile(r"^[0-9]+$")


def split_line(line):
    clean = line.strip()
    if not clean:
        return None, []
    parts = clean.split()
    return parts[0].upper(), parts[1:]


def parse_uint(text, low, high):
    if not NUM_RE.match(text):
        return None
    value = int(text)
    if value < low or value > high:
        return None
    return value


def parse_day(text):
    return parse_uint(text, 1, 31)


def parse_amount(text):
    return parse_uint(text, 0, 999999999)


def parse_kind(text):
    upper = text.upper()
    if upper == "INCOME" or upper == "EXPENSE":
        return upper
    return None


def valid_token(text):
    return bool(ID_RE.match(text))


def valid_id(text):
    return valid_token(text)


def valid_category(text):
    return valid_token(text)
