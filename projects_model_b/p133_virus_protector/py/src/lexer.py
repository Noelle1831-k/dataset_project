"""Token decoding and strict lexical validation for the scan protocol."""
import re

_ID = re.compile(r"^[A-Za-z0-9_]{1,20}$")
_ZONE = re.compile(r"^[A-Z]{1,12}$")
_DIGITS = re.compile(r"^\d{1,5}$")


def lex(line):
    """Split one non-blank input line into protocol tokens."""
    return line.strip().split()


def parse_int(token, low, high):
    """Return a bounded non-negative integer, or None on bad syntax."""
    if token is None or _DIGITS.match(token) is None:
        return None
    value = int(token)
    if value < low or value > high:
        return None
    return value


def valid_id(token):
    """Identifiers retain case and use a conservative ASCII alphabet."""
    return token is not None and _ID.match(token) is not None


def valid_zone(token):
    """Zones are short uppercase labels used by filtering and rollups."""
    return token is not None and _ZONE.match(token) is not None
