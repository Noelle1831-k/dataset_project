"""Whitespace line tokenizer and typed token decoders."""

MAX_NOTES = 16
MAX_ID_LEN = 24


class ParsedLine:
    """Carries a command, its key/value arguments, or one parse error."""

    def __init__(self, command, args, error):
        self.command = command
        self.args = args
        self.error = error


def parse_line(line):
    """Split one protocol line into an uppercase command and unique fields."""
    fields = line.split()
    if not fields:
        return ParsedLine("", {}, None)
    command = fields[0].upper()
    if not command.isalpha():
        return ParsedLine(command, {}, "SYNTAX")
    args = {}
    for field in fields[1:]:
        if "=" not in field:
            return ParsedLine(command, {}, "SYNTAX")
        key, value = field.split("=", 1)
        if not key or not value or key in args:
            return ParsedLine(command, {}, "SYNTAX")
        args[key] = value
    return ParsedLine(command, args, None)


def parse_uint(text, low, high):
    """Decode a plain non-negative decimal integer and enforce its bounds."""
    if not text or any(ch < "0" or ch > "9" for ch in text):
        return None, "VALUE"
    value = 0
    for ch in text:
        value = value * 10 + (ord(ch) - ord("0"))
    invalid = value < low or value > high
    return (None, "VALUE") if invalid else (value, None)


def parse_id(text):
    """Validate the compact identifier grammar used by track keys."""
    if not text or len(text) > MAX_ID_LEN:
        return None, "VALUE"
    for ch in text:
        if not (ch.isascii() and (ch.isalnum() or ch == "_")):
            return None, "VALUE"
    return text, None


def parse_notes(text):
    """Decode a comma-separated MIDI motif with at most MAX_NOTES members."""
    parts = text.split(",")
    if len(parts) > MAX_NOTES:
        return None, "VALUE"
    notes = []
    for part in parts:
        value, err = parse_uint(part, 0, 127)
        if err is not None:
            return None, err
        notes.append(value)
    if not notes:
        return None, "SYNTAX"
    return notes, None


def check_args(args, allowed):
    """Reject fields outside a command's declared argument vocabulary."""
    for key in args:
        if key not in allowed:
            return "SYNTAX"
    return None
