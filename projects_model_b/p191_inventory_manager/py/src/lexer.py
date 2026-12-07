"""Line tokenizer and strict scalar decoders for the inventory protocol."""

MAX_LINE_FIELDS = 8


class LexError(Exception):
    """Protocol error carrying a stable public code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a physical input line into whitespace-delimited tokens."""
    return line.strip().split()


def parse_int(text, lo, hi):
    """Parse the grammar -?[0-9]+ and enforce the inclusive range."""
    if text is None or text == "":
        raise LexError("NUMBER")
    start = 1 if text[0] == "-" else 0
    if start == len(text):
        raise LexError("NUMBER")
    for ch in text[start:]:
        if ch < "0" or ch > "9":
            raise LexError("NUMBER")
    value = int(text)
    if value < lo or value > hi:
        raise LexError("RANGE")
    return value


def parse_request(line):
    """Return (command, fields) or None for a blank line."""
    tokens = tokenize(line)
    if not tokens:
        return None
    command = tokens[0].upper()
    if len(tokens) - 1 > MAX_LINE_FIELDS:
        raise LexError("ARG")
    fields = {}
    for token in tokens[1:]:
        if "=" not in token:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        key = key.lower()
        if not key or value == "" or key in fields:
            raise LexError("ARG")
        fields[key] = value
    return command, fields


def validate_fields(fields, allowed, required):
    """Reject unknown keys and missing required keys."""
    for key in fields:
        if key not in allowed:
            raise LexError("ARG")
    for key in required:
        if key not in fields:
            raise LexError("ARG")
