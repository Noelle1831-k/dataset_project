"""Line tokenization and strict argument decoding for the dungeon CLI."""

COMMANDS = {
    "INIT": (("width", "height", "budget"), ()),
    "PLACE": (("id", "kind", "x", "y", "value", "risk"), ()),
    "LINK": (("from", "to"), ()),
    "REMOVE": (("id",), ()),
    "QUERY": ((), ("kind", "min_value", "max_risk", "sort", "top")),
    "REPORT": ((), ()),
    "ROLLBACK": ((), ("steps",)),
    "EXIT": ((), ()),
    "QUIT": ((), ()),
}


class LexError(Exception):
    """A deterministic, field-attributed syntax rejection."""

    def __init__(self, code, field=None):
        super().__init__(code)
        self.code = code
        self.field = field


def split_tokens(line):
    """Split a non-empty input line into command and raw key/value fields."""
    text = line.strip()
    if not text or text.startswith("#"):
        return None
    parts = text.split()
    command = parts[0].upper()
    fields = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        if not key or not value or key in fields:
            raise LexError("SYNTAX")
        fields[key] = value
    return command, fields


def parse_command(line):
    """Decode one line, validating command shape and allowed field names."""
    parsed = split_tokens(line)
    if parsed is None:
        return None
    command, fields = parsed
    if command not in COMMANDS:
        raise LexError("UNKNOWN", command)
    required, optional = COMMANDS[command]
    allowed = set(required) | set(optional)
    for key in fields:
        if key not in allowed:
            raise LexError("ARG", key)
    for key in required:
        if key not in fields:
            raise LexError("ARG", key)
    for key in ("id", "from", "to"):
        if key in fields and not is_id(fields[key]):
            raise LexError("ARG", key)
    return command, fields


def is_uint(text):
    """Return whether text is a plain non-negative decimal integer."""
    return bool(text) and all("0" <= ch <= "9" for ch in text)


def decode_uint(text, field, low=0, high=1000000000):
    """Decode a bounded unsigned integer or raise a field-specific error."""
    if not is_uint(text):
        raise LexError("ARG", field)
    number = int(text)
    if number < low or number > high:
        raise LexError("ARG", field)
    return number


def is_id(text):
    """Return whether text is a canonical short identifier."""
    if not 1 <= len(text) <= 12 or not ("A" <= text[0].upper() <= "Z"):
        return False
    return all(ch.isascii() and (ch.isalnum() or ch == "_") for ch in text)


def require_id(fields, key):
    """Decode and validate an identifier field."""
    value = fields.get(key)
    if value is None or not is_id(value):
        raise LexError("ARG", key)
    return value
