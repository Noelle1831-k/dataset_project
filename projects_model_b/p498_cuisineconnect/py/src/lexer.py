"""Line tokenization and typed argument decoding."""
import re


class LexError(Exception):
    """Syntax or argument decoding failure."""

    def __init__(self, code, detail=""):
        super().__init__(code)
        self.code = code
        self.detail = detail


def tokenize(line):
    """Return (uppercase command, argument dict) or None for blank lines."""
    text = line.strip()
    if not text:
        return None
    words = text.split()
    command = words[0].upper()
    args = {}
    for word in words[1:]:
        if "=" not in word:
            raise LexError("SYNTAX", word)
        key, value = word.split("=", 1)
        key = key.lower()
        if not key or value == "":
            raise LexError("SYNTAX", word)
        if key in args:
            raise LexError("DUP_ARG", key)
        args[key] = value
    return command, args


def parse_int(args, key, minimum=None, maximum=None, required=False, default=0):
    """Decode a bounded base-ten integer argument."""
    if key not in args:
        if required:
            raise LexError("MISSING_ARG", key)
        return default
    if re.fullmatch(r"[+-]?[0-9]+", args[key]) is None:
        raise LexError("BAD_INT", key)
    value = int(args[key])
    if minimum is not None and value < minimum:
        raise LexError("BAD_RANGE", key)
    if maximum is not None and value > maximum:
        raise LexError("BAD_RANGE", key)
    return value


def parse_choice(args, key, choices, default=None):
    """Decode a lower-case enumerated argument."""
    if key not in args:
        if default is None:
            raise LexError("MISSING_ARG", key)
        return default
    value = args[key].lower()
    if value not in choices:
        raise LexError("BAD_CHOICE", key)
    return value


def parse_csv(args, key):
    """Split a comma list while discarding empty entries."""
    if key not in args:
        return []
    return [part for part in args[key].split(",") if part]

def reject_unknown(args, allowed):
    """Reject any key outside the command's documented surface."""
    for key in args:
        if key not in allowed:
            raise LexError("UNKNOWN_ARG", key)
