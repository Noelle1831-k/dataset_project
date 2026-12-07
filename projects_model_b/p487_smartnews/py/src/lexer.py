"""Line tokenizer and strict scalar decoders for the SmartNews CLI."""

MAX_LINE = 8192
MAX_FIELDS = 12


class CliError(Exception):
    """Protocol failure carrying a stable ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def _valid_key(key):
    if not key or len(key) > 20:
        return False
    return all(("a" <= ch <= "z") or ("0" <= ch <= "9") or ch == "_" for ch in key)


def parse_line(line):
    """Return (canonical command, fields), ignoring an empty line."""
    if len(line) > MAX_LINE:
        raise CliError("SYNTAX")
    parts = line.strip().split()
    if not parts:
        return None, {}
    if len(parts) - 1 > MAX_FIELDS:
        raise CliError("SYNTAX")
    command = parts[0].upper()
    if not command or not all("A" <= ch <= "Z" for ch in command):
        raise CliError("SYNTAX")
    fields = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            raise CliError("SYNTAX")
        key, value = token.split("=", 1)
        key = key.lower()
        if not _valid_key(key) or not value or key in fields:
            raise CliError("SYNTAX")
        if any(ch.isspace() for ch in value):
            raise CliError("SYNTAX")
        fields[key] = value
    return command, fields


def ensure_keys(fields, allowed, required):
    """Reject unknown or missing fields with a protocol ARG error."""
    for key in fields:
        if key not in allowed:
            raise CliError("ARG")
    for key in required:
        if key not in fields:
            raise CliError("ARG")


def as_int(fields, key, minimum, maximum, required=True, default=None):
    """Decode a signed decimal integer and enforce an inclusive range."""
    if key not in fields:
        if required:
            raise CliError("ARG")
        return default
    text = fields[key]
    negative = text.startswith("-")
    digits = text[1:] if negative else text
    if not digits or len(digits) > 9 or not all("0" <= ch <= "9" for ch in digits):
        raise CliError("ARG")
    value = int(text)
    if value < minimum or value > maximum:
        raise CliError("RANGE")
    return value


def as_word(fields, key, maximum=24, required=True):
    """Decode a bounded ASCII identifier."""
    if key not in fields:
        if required:
            raise CliError("ARG")
        return None
    value = fields[key]
    if not value or len(value) > maximum:
        raise CliError("ARG")
    for ch in value:
        if not (("a" <= ch <= "z") or ("A" <= ch <= "Z") or
                ("0" <= ch <= "9") or ch in "_-"):
            raise CliError("ARG")
    return value
