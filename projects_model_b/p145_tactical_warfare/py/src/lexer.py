"""Line tokenizer and strict primitive decoders for the battle protocol."""

MAX_ARGS = 12
MAX_TOKEN = 64


class ParsedLine:
    """A validated command word plus unique key=value arguments."""

    def __init__(self, command, args):
        self.command = command
        self.args = args

    def has(self, key):
        return key in self.args

    def value(self, key, default=None):
        return self.args.get(key, default)

    def integer(self, key, default=None, low=None, high=None):
        text = self.args.get(key)
        if text is None:
            return default, None if default is not None else "SYNTAX"
        if not _is_integer(text):
            return None, "ARG"
        number = int(text)
        if low is not None and number < low:
            return None, "ARG"
        if high is not None and number > high:
            return None, "ARG"
        return number, None


def _is_integer(text):
    if not text:
        return False
    start = 1 if text[0] in "+-" else 0
    if start == len(text):
        return False
    for char in text[start:]:
        if char < "0" or char > "9":
            return False
    return True


def is_identifier(text):
    """Return True for the unit-id alphabet used by every language port."""
    if not text or len(text) > 20:
        return False
    for char in text:
        if not (char.isascii() and (char.isalnum() or char == "_")):
            return False
    return True


def parse_line(text):
    """Decode one physical line; a blank line yields (None, None)."""
    stripped = text.strip()
    if not stripped:
        return None, None
    fields = stripped.split()
    if len(fields) > MAX_ARGS + 1:
        return None, "SYNTAX"
    command = fields[0]
    if not command or len(command) > 24 or not command.isascii() or not command.isalpha():
        return None, "SYNTAX"
    args = {}
    for field in fields[1:]:
        if len(field) > MAX_TOKEN or field.count("=") != 1:
            return None, "SYNTAX"
        key, value = field.split("=", 1)
        if not key or not value or not key.isascii() or not key.isalpha() or not key.islower():
            return None, "SYNTAX"
        if key in args:
            return None, "SYNTAX"
        args[key] = value
    return ParsedLine(command, args), None
