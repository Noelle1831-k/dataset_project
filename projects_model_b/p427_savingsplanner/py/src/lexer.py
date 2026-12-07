"""Line tokenizer plus typed field decoders for the SavingsPlanner protocol."""
import re

VERBS = (
    "INCOME", "EXPENSE", "GOAL", "FUND", "REPORT", "LEADERBOARD", "ROLLBACK",
    "EXIT", "QUIT",
)
MAX_FIELDS = 8
MAX_VALUE_LEN = 24
MAX_KEY_LEN = 15
INT64_MIN = -(2 ** 63)
INT64_MAX = 2 ** 63 - 1
_KEY_RE = re.compile(r"^[a-z][a-z_]{0,14}$")
_INT_RE = re.compile(r"^-(?:[0-9]+)$|^[0-9]+$")
_VERB_RE = re.compile(r"^[A-Z][A-Z0-9]{0,23}$")


class ProtocolError(Exception):
    """Carries one protocol error code such as SYNTAX or NOT_FOUND."""

    def __init__(self, code):
        Exception.__init__(self, code)
        self.code = code


def tokenize(line):
    """Splits a raw input line into (verb, ordered field dict)."""
    parts = line.split()
    if not parts:
        raise ProtocolError("EMPTY")
    verb = parts[0]
    if not _VERB_RE.match(verb):
        raise ProtocolError("SYNTAX")
    if verb not in VERBS:
        raise ProtocolError("UNKNOWN")
    fields = {}
    if len(parts) - 1 > MAX_FIELDS:
        raise ProtocolError("SYNTAX")
    for token in parts[1:]:
        if "=" not in token:
            raise ProtocolError("SYNTAX")
        key, _, value = token.partition("=")
        if not _KEY_RE.match(key):
            raise ProtocolError("SYNTAX")
        if key in fields:
            raise ProtocolError("SYNTAX")
        if not value:
            raise ProtocolError("SYNTAX")
        if len(value) > MAX_VALUE_LEN:
            raise ProtocolError("RANGE")
        fields[key] = value
    return verb, fields


def parse_int(text):
    """Strict decimal decoder with explicit overflow rejection."""
    if not _INT_RE.match(text):
        raise ProtocolError("TYPE")
    value = int(text, 10)
    if value < INT64_MIN or value > INT64_MAX:
        raise ProtocolError("RANGE")
    return value


def need_int(fields, key):
    """Reads a mandatory integer field."""
    if key not in fields:
        raise ProtocolError("SYNTAX")
    return parse_int(fields[key])


def opt_int(fields, key):
    """Reads an optional integer field, returning None when absent."""
    if key not in fields:
        return None
    return parse_int(fields[key])


def need_str(fields, key, max_len=MAX_VALUE_LEN):
    """Reads a mandatory string field and bounds its length."""
    if key not in fields:
        raise ProtocolError("SYNTAX")
    value = fields[key]
    if len(value) > max_len:
        raise ProtocolError("RANGE")
    return value


def opt_str(fields, key, max_len=MAX_VALUE_LEN):
    """Reads an optional string field with a length guard."""
    if key not in fields:
        return None
    value = fields[key]
    if len(value) > max_len:
        raise ProtocolError("RANGE")
    return value


def reject_extra(fields, allowed):
    """Rejects any field key outside the command's allow-list."""
    for key in fields:
        if key not in allowed:
            raise ProtocolError("SYNTAX")
