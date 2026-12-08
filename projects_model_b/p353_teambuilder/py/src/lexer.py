"""Canonical line tokenizer and typed argument decoders."""
class LexError(Exception):
    """A recoverable protocol or argument error."""
    def __init__(self, code):
        super().__init__(code)
        self.code = code


def lex_line(line):
    """Split one command line into an uppercase verb and lowercase key map."""
    text = line.strip()
    if not text:
        return "", {}
    parts = text.split()
    verb = parts[0]
    if not verb.isascii() or not verb.isalpha():
        raise LexError("SYNTAX")
    args = {}
    for item in parts[1:]:
        if "=" not in item:
            raise LexError("SYNTAX")
        key, value = item.split("=", 1)
        if not key or not value or not key.isascii():
            raise LexError("SYNTAX")
        if not key[0].islower() or not all(c.islower() or c.isdigit() or c == "_" for c in key):
            raise LexError("SYNTAX")
        if key in args:
            raise LexError("SYNTAX")
        args[key] = value
    return verb.upper(), args


def parse_integer(text):
    """Parse a strict base-10 signed integer without library laxness."""
    if len(text) == 0 or len(text) > 18:
        raise LexError("ARG")
    negative = text[0] == "-"
    body = text[1:] if negative else text
    if not body:
        raise LexError("ARG")
    for char in body:
        if char < "0" or char > "9":
            raise LexError("ARG")
    return int(text)


def decode_int(args, key, default=0, required=False, low=0, high=1000000):
    """Return a bounded integer or raise a stable error code."""
    if key not in args:
        if required:
            raise LexError("ARG")
        return default
    value = parse_integer(args[key])
    if value < low or value > high:
        raise LexError("ARG")
    return value


def decode_choice(args, key, choices, default=None, required=True):
    """Return a validated enum member."""
    if key not in args:
        if required:
            raise LexError("ARG")
        return default
    value = args[key]
    if value not in choices:
        raise LexError("ARG")
    return value


def decode_ident(args, key, required=False, default=""):
    """Accept a compact ASCII identifier used for all entity ids and names."""
    if key not in args:
        if required:
            raise LexError("ARG")
        return default
    value = args[key]
    if not 1 <= len(value) <= 24:
        raise LexError("ARG")
    for char in value:
        if not (char.isascii() and (char.isalnum() or char in "_-")):
            raise LexError("ARG")
    return value


def ensure_keys(args, allowed):
    """Reject options outside a command's public vocabulary."""
    for key in args:
        if key not in allowed:
            raise LexError("SYNTAX")
