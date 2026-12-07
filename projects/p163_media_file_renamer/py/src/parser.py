"""Tokenizing plus scalar validation helpers shared by every command."""

KINDS = ("IMG", "VID", "AUD")
FIELDS = ("name", "kind", "dur", "size", "date")
ID_CHARS = set("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789._-")
NAME_MAX = 60
ID_MAX = 16
SIZE_MAX = 10485760
DUR_MAX = 86400000
DATE_MIN = 19700101
DATE_MAX = 21001231
HIST_MAX = 32


class CmdError(Exception):
    """Domain rejection carrying the ERR code printed on stdout."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    text = line.strip()
    if not text:
        return []
    parts = text.split()
    return parts


def parse_int(token):
    """Strict decimal integer parse; returns None on malformed text."""
    text = token.strip()
    if not text:
        return None
    body = text[1:] if text[0] in "+-" else text
    if not body:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    return int(text)


def in_range(value, low, high):
    return value is not None and low <= value <= high


def read_int(token, low, high, code="ARG"):
    value = parse_int(token)
    if value is None:
        raise CmdError("ARG")
    if value < low or value > high:
        raise CmdError(code)
    return value


def valid_word(text, limit):
    if not text or len(text) > limit:
        return False
    for ch in text:
        if ch not in ID_CHARS:
            return False
    return True


def valid_id(text):
    return valid_word(text, ID_MAX)


def valid_name(text):
    return valid_word(text, NAME_MAX)


def valid_kind(text):
    return text in KINDS


def valid_field(text):
    return text in FIELDS


def decode_optional(text):
    return "" if text == "-" else text


def arity(args, want):
    if len(args) != want:
        raise CmdError("ARG")
