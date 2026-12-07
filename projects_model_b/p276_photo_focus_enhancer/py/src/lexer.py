"""Line lexer for the focus-enhancer command protocol."""

COMMANDS = (
    "REGISTER",
    "FEED",
    "ENHANCE",
    "METRICS",
    "FILTER",
    "ROLLBACK",
    "INSPECT",
)
STOP_WORDS = ("EXIT", "QUIT")
ID_CHARS = "abcdefghijklmnopqrstuvwxyz0123456789_"
MAX_ID_LEN = 24
MAX_INT_DIGITS = 9


def split_fields(text):
    """Split key=value fields, returning None when a field is malformed."""
    if not text:
        return []
    fields = []
    for part in text.split():
        if part.count("=") != 1:
            return None
        key, value = part.split("=")
        if not key or not value:
            return None
        for position, field in enumerate(fields):
            if field[0] == key:
                return None
        fields.append((key, value))
    return fields


def parse_int(text):
    """Strict signed decimal decoder; None means the token is not an integer."""
    if not text or len(text) > MAX_INT_DIGITS:
        return None
    body = text[1:] if text[0] == "-" else text
    if not body:
        return None
    for char in body:
        if char < "0" or char > "9":
            return None
    return int(text)


def decode_id(text):
    """Validate an asset identifier and echo it back when legal."""
    if not text or len(text) > MAX_ID_LEN:
        return None
    for char in text:
        if char not in ID_CHARS:
            return None
    return text


def decode_command(line):
    """Decode one raw line into (command, args, error)."""
    parts = line.split()
    if not parts:
        return (None, {}, "EMPTY")
    head = parts[0]
    if head in STOP_WORDS:
        return ("EXIT", {}, None)
    if head not in COMMANDS:
        return (None, {}, "UNKNOWN_CMD")
    fields = split_fields(" ".join(parts[1:]))
    if fields is None:
        return (head, {}, "SYNTAX")
    args = {}
    for key, value in fields:
        args[key] = value
    return (head, args, None)
