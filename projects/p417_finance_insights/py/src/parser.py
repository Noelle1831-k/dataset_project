MAX_ID = 999999
MAX_AMOUNT = 1_000_000_000
MAX_CATEGORY = 16


def all_digits(text):
    if len(text) == 0:
        return False
    for ch in text:
        if ch < "0" or ch > "9":
            return False
    return True


def is_leap(year):
    if year % 400 == 0:
        return True
    if year % 100 == 0:
        return False
    return year % 4 == 0


def days_in_month(year, month):
    values = [31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31]
    if month == 2 and is_leap(year):
        return 29
    return values[month - 1]


def parse_id(text):
    if not all_digits(text):
        raise ValueError("BAD_ID")
    value = int(text)
    if value < 1 or value > MAX_ID:
        raise ValueError("BAD_ID")
    return value


def parse_type(text):
    if text == "I" or text == "E":
        return text
    raise ValueError("BAD_TYPE")


def parse_amount(text):
    if not all_digits(text):
        raise ValueError("BAD_AMOUNT")
    value = int(text)
    if value < 1 or value > MAX_AMOUNT:
        raise ValueError("BAD_AMOUNT")
    return value


def parse_category(text):
    if len(text) == 0 or len(text) > MAX_CATEGORY:
        raise ValueError("BAD_CATEGORY")
    first = text[0]
    if first < "a" or first > "z":
        raise ValueError("BAD_CATEGORY")
    for ch in text[1:]:
        if not (("a" <= ch <= "z") or ("0" <= ch <= "9") or ch == "_"):
            raise ValueError("BAD_CATEGORY")
    return text


def parse_date(text):
    if len(text) != 8 or not all_digits(text):
        raise ValueError("BAD_DATE")
    year = int(text[0:4])
    month = int(text[4:6])
    day = int(text[6:8])
    if year < 2000 or year > 2099:
        raise ValueError("BAD_DATE")
    if month < 1 or month > 12:
        raise ValueError("BAD_DATE")
    limit = days_in_month(year, month)
    if day < 1 or day > limit:
        raise ValueError("BAD_DATE")
    return year * 10000 + month * 100 + day


def parse_filter_type(text):
    if text == "ALL":
        return "A"
    if text == "I" or text == "E":
        return text
    raise ValueError("BAD_FILTER")


def parse_filter_category(text):
    if text == "ALL":
        return None
    return parse_category(text)


def parse_positive(text, code):
    if not all_digits(text):
        raise ValueError(code)
    value = int(text)
    if value < 1:
        raise ValueError(code)
    return value
