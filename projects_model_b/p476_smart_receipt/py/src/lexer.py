"""Lexical decoding and strict scalar validation for the receipt engine."""
CATEGORIES = ("FOOD", "TRAVEL", "OFFICE", "UTILITY", "OTHER")
SORTS = ("id", "amount", "date", "merchant")
ORDERS = ("asc", "desc")
MAX_FIELDS = 12


class InputError(Exception):
    """A user-facing input error carrying a stable protocol code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a command tail into unique key=value fields."""
    parts = line.split()
    if len(parts) > MAX_FIELDS:
        raise InputError("BAD_ARG")
    fields = {}
    for part in parts:
        if part.count("=") != 1:
            raise InputError("SYNTAX")
        key, value = part.split("=", 1)
        if not key or not value or key in fields:
            raise InputError("SYNTAX")
        fields[key] = value
    return fields


def check_fields(fields, required, allowed):
    """Validate presence and the exact key vocabulary of a field map."""
    for key in required:
        if key not in fields:
            raise InputError("BAD_ARG")
    for key in fields:
        if key not in allowed:
            raise InputError("BAD_ARG")


def parse_int(value, low, high):
    """Parse an unsigned ASCII integer within inclusive bounds."""
    if not value or any(ch < "0" or ch > "9" for ch in value):
        raise InputError("BAD_ARG")
    number = int(value)
    if number < low or number > high:
        raise InputError("BAD_ARG")
    return number


def valid_date(number):
    """Return whether a YYYYMMDD integer is a real Gregorian date."""
    year, month, day = number // 10000, (number // 100) % 100, number % 100
    if month < 1 or month > 12 or day < 1:
        return False
    lengths = (31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31)
    limit = lengths[month - 1]
    if month == 2 and (year % 400 == 0 or (year % 4 == 0 and year % 100 != 0)):
        limit = 29
    return day <= limit


def validate_id(value):
    """Accept a compact ASCII identifier of one to twelve characters."""
    if not value or len(value) > 12:
        raise InputError("BAD_ARG")
    if any(not (ch.isascii() and (ch.isalnum() or ch == "_")) for ch in value):
        raise InputError("BAD_ARG")
    return value


def validate_merchant(value):
    """Accept a visible, whitespace-free merchant token."""
    if not value or len(value) > 24:
        raise InputError("BAD_ARG")
    if any(ord(ch) < 33 or ord(ch) > 126 for ch in value):
        raise InputError("BAD_ARG")
    return value


def parse_category(value):
    """Validate one canonical expense category."""
    if value not in CATEGORIES:
        raise InputError("BAD_ARG")
    return value


def parse_sort(value):
    """Validate a supported ordering key."""
    if value not in SORTS:
        raise InputError("BAD_ARG")
    return value


def parse_order(value):
    """Validate ascending or descending order."""
    if value not in ORDERS:
        raise InputError("BAD_ARG")
    return value
