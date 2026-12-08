"""Domain entities, limits, token validation, and status labels."""

MAX_SERIES = 64
MAX_POINTS = 48
MAX_ID = 12
MAX_LABEL = 16
VALUE_MIN = -1000000
VALUE_MAX = 1000000
HORIZON_MAX = 12
TOP_MAX = 64

ST_OK = 0
ST_BAD_ARG = 1
ST_NOT_FOUND = 2
ST_EMPTY = 3
ST_RANGE = 4
ST_LIMIT = 5
ST_DUP = 6
ST_BAD_ID = 7

STATUS_CODES = {
    ST_BAD_ARG: "ARG",
    ST_NOT_FOUND: "NOT_FOUND",
    ST_EMPTY: "EMPTY",
    ST_RANGE: "RANGE",
    ST_LIMIT: "LIMIT",
    ST_DUP: "DUP_ID",
    ST_BAD_ID: "BAD_ID",
}


class Series:
    """A named ordered integer observation stream."""

    def __init__(self, series_id, label):
        self.series_id = series_id
        self.label = label
        self.values = []


def valid_token(text, maximum):
    """Accept compact ASCII identifiers with underscores and hyphens."""
    if text is None or not text or len(text) > maximum:
        return False
    for ch in text:
        if not ("a" <= ch <= "z" or "A" <= ch <= "Z" or "0" <= ch <= "9" or ch in "_-"):
            return False
    return True


def valid_id(text):
    return valid_token(text, MAX_ID)


def valid_label(text):
    return valid_token(text, MAX_LABEL)


def make_series(series_id, label):
    """Build a validated entity or return None for bad tokens."""
    if not valid_id(series_id) or not valid_label(label):
        return None
    return Series(series_id, label)


def append_value(series, value):
    """Append one bounded value while preserving the point limit."""
    if len(series.values) >= MAX_POINTS:
        return False
    series.values.append(value)
    return True


def set_value(series, index, value):
    """Replace a zero-based observation, returning its previous value."""
    if index < 0 or index >= len(series.values):
        return None
    old = series.values[index]
    series.values[index] = value
    return old
