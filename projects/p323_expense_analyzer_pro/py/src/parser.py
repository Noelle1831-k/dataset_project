"""Tokenizing, validation and calendar helpers for the expense CLI."""

AMOUNT_LIMIT = 1000000000
ID_LIMIT = 24
CAT_LIMIT = 16
DATE_MIN_YEAR = 2000
DATE_MAX_YEAR = 2100


def tokenize(line):
    """Split a raw input line on runs of whitespace."""
    return line.split()


def ascii_digits(text):
    """Return True when every character of text is an ASCII decimal digit."""
    if len(text) == 0:
        return False
    for ch in text:
        if ch < "0" or ch > "9":
            return False
    return True


def parse_amount(text):
    """Parse a non-negative cent amount, or None when out of domain."""
    if not ascii_digits(text):
        return None
    value = int(text)
    if value > AMOUNT_LIMIT:
        return None
    return value


def parse_id(text):
    """Accept lowercase letters, digits and underscores, length 1..ID_LIMIT."""
    if len(text) == 0 or len(text) > ID_LIMIT:
        return None
    for ch in text:
        ok = ch == "_" or ("a" <= ch <= "z") or ("0" <= ch <= "9")
        if not ok:
            return None
    return text


def parse_category(text):
    """Accept lowercase ASCII letters only, length 1..CAT_LIMIT."""
    if len(text) == 0 or len(text) > CAT_LIMIT:
        return None
    for ch in text:
        if ch < "a" or ch > "z":
            return None
    return text


def leap_year(year):
    """Gregorian leap-year predicate."""
    if year % 400 == 0:
        return True
    if year % 100 == 0:
        return False
    return year % 4 == 0


def days_in_month(year, month):
    """Return the calendar length of a month."""
    lengths = [31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31]
    if month == 2 and leap_year(year):
        return 29
    return lengths[month - 1]


def parse_date(text):
    """Parse YYYYMMDD into an int, validating the real calendar."""
    if len(text) != 8 or not ascii_digits(text):
        return None
    year = int(text[0:4])
    month = int(text[4:6])
    day = int(text[6:8])
    if year < DATE_MIN_YEAR or year > DATE_MAX_YEAR:
        return None
    if month < 1 or month > 12:
        return None
    if day < 1 or day > days_in_month(year, month):
        return None
    return year * 10000 + month * 100 + day


def parse_count(text, low, high):
    """Parse a bounded non-negative decimal count."""
    if not ascii_digits(text):
        return None
    value = int(text)
    if value < low or value > high:
        return None
    return value
