"""Line tokenization and typed protocol decoding for TimeScheduler."""

import re


class CommandError(Exception):
    """A protocol error carrying a stable ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


_ID_RE = re.compile(r"^[A-Za-z0-9_-]{1,32}$")
_SORT_KEYS = ("id", "title", "priority", "duration", "start")


def tokenize(line):
    """Split a non-empty input line into raw tokens."""
    return line.split()


def parse_int(text, low, high):
    """Decode one bounded decimal integer or raise RANGE."""
    try:
        value = int(text, 10)
    except (TypeError, ValueError):
        raise CommandError("SYNTAX")
    if value < low or value > high:
        raise CommandError("RANGE")
    return value


def parse_id(text):
    """Validate and return a task identifier."""
    if _ID_RE.fullmatch(text) is None:
        raise CommandError("SYNTAX")
    return text


def parse_title(text):
    """Validate and return a single-token title."""
    if _ID_RE.fullmatch(text) is None:
        raise CommandError("SYNTAX")
    return text


def parse_status(text):
    """Decode a status token using an explicit membership check."""
    value = text.upper()
    if value not in ("PENDING", "ACTIVE", "DONE"):
        raise CommandError("RANGE")
    return value


def parse_key_value(text):
    """Split a strict key=value token into lower-case key and value."""
    if text.count("=") != 1:
        raise CommandError("SYNTAX")
    key, value = text.split("=")
    if not key or not value:
        raise CommandError("SYNTAX")
    return key.lower(), value


def parse_filter_args(tokens):
    """Decode all FILTER criteria into a normalized dictionary."""
    if not tokens:
        raise CommandError("SYNTAX")
    criteria = {"sort": "id", "order": "asc", "limit": 100, "pmin": 0, "pmax": 100}
    seen = set()
    for token in tokens:
        key, value = parse_key_value(token)
        op = "="
        if key.endswith(">"):
            key, op = key[:-1], ">="
        elif key.endswith("<"):
            key, op = key[:-1], "<="
        if key in seen:
            raise CommandError("SYNTAX")
        seen.add(key)
        if key == "status":
            if op != "=":
                raise CommandError("SYNTAX")
            criteria["status"] = parse_status(value)
        elif key == "scheduled":
            if op != "=" or value.lower() not in ("yes", "no"):
                raise CommandError("SYNTAX")
            criteria["scheduled"] = value.lower() == "yes"
        elif key == "priority":
            number = parse_int(value, 0, 100)
            if op == "=":
                criteria["pmin"] = number
                criteria["pmax"] = number
            elif op == ">=":
                criteria["pmin"] = number
            elif op == "<=":
                criteria["pmax"] = number
            else:
                criteria["pmax"] = number - 1
        elif key == "sort":
            if op != "=" or value.lower() not in _SORT_KEYS:
                raise CommandError("SYNTAX")
            criteria["sort"] = value.lower()
        elif key == "order":
            if op != "=" or value.lower() not in ("asc", "desc"):
                raise CommandError("SYNTAX")
            criteria["order"] = value.lower()
        elif key == "limit":
            if op != "=":
                raise CommandError("SYNTAX")
            criteria["limit"] = parse_int(value, 1, 100)
        else:
            raise CommandError("SYNTAX")
    return criteria
