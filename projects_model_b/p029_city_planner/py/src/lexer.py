"""Line tokenizer and typed argument decoders for the city planner CLI."""

FIELD_KEYS = {
    "INIT": {"budget"},
    "BUILD": {"id", "kind", "district"},
    "UPGRADE": {"id"},
    "DEMOLISH": {"id"},
    "STEP": {"n"},
    "ROLLBACK": {"n"},
    "QUERY": {"mode", "kind", "district", "sort", "order", "limit"},
}


class LexError(Exception):
    """A recoverable protocol error carrying a stable output code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def _is_int_literal(text):
    if not text or len(text) > 12:
        return False
    body = text[1:] if text[0] == "-" else text
    return bool(body) and body.isdigit()


def parse_int(fields, key, default, low, high):
    """Decode one bounded integer field, returning a default when absent."""
    if key not in fields:
        return default
    text = fields[key]
    if not _is_int_literal(text):
        raise LexError("SYNTAX")
    value = int(text)
    if value < low or value > high:
        raise LexError("RANGE")
    return value


def parse_ident(fields, key, required=True):
    """Decode a short ASCII identifier or district name."""
    if key not in fields:
        if required:
            raise LexError("SYNTAX")
        return None
    text = fields[key]
    if not text or len(text) > 16:
        raise LexError("SYNTAX")
    for char in text:
        if not (char.isascii() and (char.isalnum() or char in "_-")):
            raise LexError("SYNTAX")
    return text


def parse_fields(parts):
    """Convert key=value tokens into a mapping and reject duplicates."""
    fields = {}
    for part in parts:
        if "=" not in part:
            raise LexError("SYNTAX")
        key, value = part.split("=", 1)
        if not key or not value or key in fields:
            raise LexError("SYNTAX")
        fields[key] = value
    return fields


def parse_line(line):
    """Return (upper-case command, fields), or None for an empty line."""
    parts = line.split()
    if not parts:
        return None
    command = parts[0].upper()
    if command in ("EXIT", "QUIT"):
        if len(parts) != 1:
            raise LexError("SYNTAX")
        return command, {}
    if command not in FIELD_KEYS:
        raise LexError("COMMAND")
    fields = parse_fields(parts[1:])
    for key in fields:
        if key not in FIELD_KEYS[command]:
            raise LexError("SYNTAX")
    return command, fields
