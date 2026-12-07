"""Line tokenization, argument decoding, and typed value validation."""
import re

ID_RE = re.compile(r"^[A-Za-z0-9_-]{1,16}$")
NAME_RE = re.compile(r"^[A-Za-z0-9_-]{1,16}$")
KEY_RE = re.compile(r"^[A-Za-z_][A-Za-z_]*$")
WEEKDAY_MASK = {
    "MON": 1 << 0, "TUE": 1 << 1, "WED": 1 << 2, "THU": 1 << 3,
    "FRI": 1 << 4, "SAT": 1 << 5, "SUN": 1 << 6,
}

class LexError(Exception):
    """Carries a stable protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a command line into whitespace-separated tokens."""
    return line.strip().split()


def decode_args(tokens):
    """Decode key=value tokens into a dictionary with duplicate checks."""
    args = {}
    if len(tokens) > 17:
        raise LexError("SYNTAX")
    for token in tokens:
        if "=" not in token:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        if not KEY_RE.match(key):
            raise LexError("BAD_KEY")
        if not value:
            raise LexError("BAD_VALUE")
        if key in args:
            raise LexError("DUPLICATE_ARG")
        args[key] = value
    return args


def parse_int(raw, low, high):
    """Parse a strict decimal integer inside an inclusive range."""
    if not raw or not raw.isdigit():
        raise LexError("BAD_VALUE")
    value = int(raw)
    if value < low or value > high:
        raise LexError("BAD_VALUE")
    return value


def parse_id(raw):
    """Validate a short stable entity identifier."""
    if not raw or not ID_RE.match(raw):
        raise LexError("BAD_ID")
    return raw


def parse_name(raw):
    """Validate a display token for a routine."""
    if not raw or not NAME_RE.match(raw):
        raise LexError("BAD_VALUE")
    return raw


def parse_days(raw):
    """Decode a comma-separated weekday list into a seven-bit mask."""
    if not raw:
        raise LexError("BAD_DAYS")
    mask = 0
    for part in raw.split(","):
        if part not in WEEKDAY_MASK:
            raise LexError("BAD_DAYS")
        bit = WEEKDAY_MASK[part]
        if mask & bit:
            raise LexError("BAD_DAYS")
        mask |= bit
    if mask == 0:
        raise LexError("BAD_DAYS")
    return mask


def require(args, *keys):
    """Raise MISSING_ARG when any required key is absent."""
    for key in keys:
        if key not in args:
            raise LexError("MISSING_ARG")


def reject_unknown(args, allowed):
    """Reject any key outside a command's accepted argument set."""
    for key in args:
        if key not in allowed:
            raise LexError("BAD_KEY")
