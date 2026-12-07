"""Token and scalar decoding for the profiler line protocol."""

MIN_INT = -1000000000
MAX_INT = 1000000000


class CommandError(Exception):
    """Transport a stable protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split one line into a command and a unique key=value map."""
    text = line.strip()
    if not text:
        return None
    parts = text.split()
    command = parts[0].upper()
    params = {}
    for raw in parts[1:]:
        if raw.count("=") != 1:
            raise CommandError("BAD_ARG")
        key, value = raw.split("=", 1)
        key = key.strip().lower()
        if not key or not value or key in params:
            raise CommandError("BAD_ARG")
        params[key] = value
    return command, params


def decode_int(text, name, minimum=MIN_INT, maximum=MAX_INT):
    """Decode a strict base-10 integer and enforce inclusive bounds."""
    sign = ""
    digits = text
    if digits[:1] in ("+", "-"):
        sign = digits[0]
        digits = digits[1:]
    if not digits or not digits.isdigit():
        raise CommandError("BAD_ARG")
    try:
        value = int(sign + digits, 10)
    except ValueError:
        raise CommandError("BAD_ARG")
    if value < minimum:
        raise CommandError("BAD_ARG")
    if value > maximum:
        raise CommandError("NOT_FOUND" if name == "index" else "BAD_ARG")
    return value


def decode_value(text):
    """Decode an observation, where NA denotes a missing value."""
    if text.upper() == "NA":
        return None
    return decode_int(text, "value")


def require(params, keys):
    """Assert that all required keys are present."""
    for key in keys:
        if key not in params:
            raise CommandError("BAD_ARG")


def reject_unknown(params, allowed):
    """Reject keys outside a command's accepted vocabulary."""
    for key in params:
        if key not in allowed:
            raise CommandError("BAD_ARG")


def decode_id(text):
    """Validate a user-facing dataset identifier."""
    if not text or len(text) > 48:
        raise CommandError("BAD_ARG")
    for char in text:
        if not (char.isalnum() or char in ("_", "-")):
            raise CommandError("BAD_ARG")
    return text


def decode_label(text):
    """Validate a compact display label or group token."""
    if not text or len(text) > 64:
        raise CommandError("BAD_ARG")
    for char in text:
        if char.isspace() or char == "=":
            raise CommandError("BAD_ARG")
    return text
