"""Line tokenizer and typed argument decoding for the schedule engine."""

ALLOWED_ID = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")


class ParseIssue(Exception):
    """Carries a protocol error code through parsing and validation."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a command line on whitespace."""
    return line.strip().split()


def parse_args(tokens):
    """Decode unique key=value tokens into a dictionary."""
    args = {}
    for token in tokens:
        if "=" not in token:
            raise ParseIssue("SYNTAX")
        key, value = token.split("=", 1)
        if not key or not value or key in args:
            raise ParseIssue("ARG")
        args[key] = value
    return args


def valid_name(value, limit=12):
    """Return True for a bounded identifier/category token."""
    if value is None or len(value) == 0 or len(value) > limit:
        return False
    if value[0] not in ALLOWED_ID:
        return False
    return all(ch in ALLOWED_ID for ch in value)


def decode_int(args, key, required=False):
    """Read an integer argument, distinguishing type and domain errors."""
    if key not in args:
        if required:
            raise ParseIssue("ARG")
        return None
    text = args[key]
    if text[0:1] == "+" or text[0:1] == "-":
        digits = text[1:]
    else:
        digits = text
    if not digits or not digits.isdigit():
        raise ParseIssue("TYPE")
    return int(text)


def require_keys(args, allowed, required):
    """Validate key names and mandatory presence."""
    for key in args:
        if key not in allowed:
            raise ParseIssue("ARG")
    for key in required:
        if key not in args:
            raise ParseIssue("ARG")
