"""Token and scalar parsing helpers shared by every command."""


def is_int(token):
    if token is None or token == "":
        return False
    start = 1 if token[0] in "+-" else 0
    if start == len(token):
        return False
    for ch in token[start:]:
        if ch < "0" or ch > "9":
            return False
    return True


def parse_int(token):
    if not is_int(token):
        return None
    try:
        return int(token)
    except ValueError:
        return None


def is_leap(year):
    return year % 4 == 0 and (year % 100 != 0 or year % 400 == 0)


def days_in_month(year, month):
    table = [31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31]
    if month == 2 and is_leap(year):
        return 29
    return table[month - 1]


def parse_date(token):
    value = parse_int(token)
    if value is None or value < 19000101 or value > 29991231:
        return None
    year = value // 10000
    month = (value // 100) % 100
    day = value % 100
    if month < 1 or month > 12 or day < 1:
        return None
    if day > days_in_month(year, month):
        return None
    return value


def parse_bounded(token, low, high):
    value = parse_int(token)
    if value is None or value < low or value > high:
        return None
    return value


def split_line(line):
    return line.strip().split()


def field_name(token):
    if token in ("steps", "sleep", "calories", "stress"):
        return token
    return None
