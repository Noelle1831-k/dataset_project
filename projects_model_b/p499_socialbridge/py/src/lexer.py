"""Line tokenizer and typed argument decoders."""


class ProtocolError(Exception):
    """Carries the stable public error code for a rejected input line."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def decode_int(text, low, high):
    """Decode a base-10 integer inside an inclusive range."""
    if text is None or text == "":
        raise ProtocolError("BAD_ARG")
    if text[0] == "+":
        text = text[1:]
    if text == "" or text[0] == "-":
        raise ProtocolError("BAD_ARG")
    if not text.isdigit():
        raise ProtocolError("BAD_ARG")
    value = int(text)
    if value < low or value > high:
        raise ProtocolError("BAD_ARG")
    return value


def decode_enum(text, allowed):
    """Accept only a member of a fixed, lowercase vocabulary."""
    if text is None:
        raise ProtocolError("BAD_ARG")
    value = text.lower()
    if value not in allowed:
        raise ProtocolError("BAD_ARG")
    return value


def decode_word(text, maximum):
    """Validate a compact identifier/name token."""
    if text is None or len(text) < 1 or len(text) > maximum:
        raise ProtocolError("BAD_ARG")
    for char in text:
        if not (char.isalnum() or char in "_-"):
            raise ProtocolError("BAD_ARG")
    return text


def tokenize(line):
    """Return (uppercase command, lowercase key map), or None for a blank line."""
    stripped = line.strip()
    if stripped == "":
        return None
    if len(stripped) > 1024:
        raise ProtocolError("SYNTAX")
    parts = stripped.split()
    command = parts[0].upper()
    if not command.isalpha():
        raise ProtocolError("SYNTAX")
    args = {}
    for token in parts[1:]:
        if "=" not in token:
            raise ProtocolError("SYNTAX")
        key, value = token.split("=", 1)
        key = key.lower()
        if not key or not key.isalpha() or value == "":
            raise ProtocolError("SYNTAX")
        if key in args:
            raise ProtocolError("SYNTAX")
        args[key] = value
    return command, args


def require_keys(args, required, optional=()):
    """Reject missing keys and any key outside the command contract."""
    allowed = set(required) | set(optional)
    for key in args:
        if key not in allowed:
            raise ProtocolError("SYNTAX")
    for key in required:
        if key not in args:
            raise ProtocolError("BAD_ARG")
