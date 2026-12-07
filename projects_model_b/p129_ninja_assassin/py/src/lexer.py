"""Line tokenizer and typed argument decoders for the ninja ledger."""
import re


class LexError(Exception):
    """Structured command error carrying a public error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


COMMANDS = {"REGISTER", "UPDATE", "REMOVE", "ROLLBACK", "FILTER", "LEADERBOARD", "REPORT", "EXIT", "QUIT"}
_ID_RE = re.compile(r"^[A-Za-z][A-Za-z0-9_-]{0,11}$")
_ZONE_RE = re.compile(r"^[a-z][a-z0-9_-]{0,11}$")
_KEY_RE = re.compile(r"^[a-z][a-z0-9_]*$")
_UINT_RE = re.compile(r"^[0-9]+$")
_SINT_RE = re.compile(r"^[+-][0-9]+$")


def tokenize(line):
    """Return (uppercase command, key/value dict); reject malformed fragments."""
    parts = line.strip().split()
    if not parts:
        raise LexError("EMPTY")
    cmd = parts[0].upper()
    if cmd not in COMMANDS:
        raise LexError("CMD")
    tokens = {}
    for part in parts[1:]:
        if "=" not in part:
            raise LexError("SYNTAX")
        key, value = part.split("=", 1)
        if not _KEY_RE.match(key) or value == "" or key in tokens:
            raise LexError("SYNTAX")
        tokens[key] = value
    return cmd, tokens


def parse_uint(text, low, high):
    """Parse canonical non-negative decimal text inside an inclusive range."""
    if not _UINT_RE.match(text) or (len(text) > 1 and text[0] == "0"):
        raise LexError("TYPE")
    value = int(text)
    if value < low or value > high:
        raise LexError("RANGE")
    return value


def parse_signed(text, low, high):
    """Parse an explicitly signed decimal delta without leading zeroes."""
    if not _SINT_RE.match(text):
        raise LexError("TYPE")
    digits = text[1:]
    if len(digits) > 1 and digits[0] == "0":
        raise LexError("TYPE")
    value = int(text)
    if value < low or value > high:
        raise LexError("RANGE")
    return value


def parse_id(text):
    """Accept a short ASCII mission identifier."""
    if not _ID_RE.match(text):
        raise LexError("TYPE")
    return text


def parse_zone(text):
    """Accept a short canonical lower-case zone name."""
    if not _ZONE_RE.match(text):
        raise LexError("TYPE")
    return text


def parse_choice(text, choices):
    """Accept one of the declared canonical status/metric strings."""
    upper = text.upper()
    if upper not in choices:
        raise LexError("ARG")
    return upper


def validate_keys(tokens, required, allowed):
    """Enforce required and permitted key sets before field decoding."""
    for key in tokens:
        if key not in allowed:
            raise LexError("KEY")
    for key in required:
        if key not in tokens:
            raise LexError("ARG")
