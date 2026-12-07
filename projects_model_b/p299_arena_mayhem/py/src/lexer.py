"""Line tokenizer and strict scalar decoders for the arena protocol."""

MAX_TOKENS = 10
MAX_LINE = 240


class ParseError(Exception):
    """A recoverable protocol error carrying a stable error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def parse_int(raw):
    """Decode a bounded signed decimal integer without language coercions."""
    if not raw:
        raise ParseError("TYPE")
    body = raw
    if body[0] in "+-":
        if body[0] == "+" or len(body) == 1:
            raise ParseError("TYPE")
        body = body[1:]
    if not body or len(body) > 5 or any(ch < "0" or ch > "9" for ch in body):
        raise ParseError("TYPE")
    value = int(raw, 10)
    if value < -99999 or value > 99999:
        raise ParseError("RANGE")
    return value


def valid_name(text):
    """Names are short ASCII identifiers and never contain protocol punctuation."""
    if not text or len(text) > 16:
        return False
    for ch in text:
        if not (ch.isascii() and (ch.isalnum() or ch == "_")):
            return False
    return True


def _valid_key(text):
    if not text or len(text) > 12:
        return False
    return all("a" <= ch <= "z" or ch == "_" for ch in text)


def parse_line(line):
    """Return (upper-case command, option dict), or None for a blank line."""
    if len(line) > MAX_LINE:
        raise ParseError("SYNTAX")
    parts = line.split()
    if not parts:
        return None
    if len(parts) > MAX_TOKENS:
        raise ParseError("SYNTAX")
    head = parts[0]
    if "=" in head or not head.isascii() or not head.isalpha():
        raise ParseError("SYNTAX")
    opts = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            raise ParseError("SYNTAX")
        key, value = token.split("=", 1)
        key = key.lower()
        if not _valid_key(key) or key in opts or not value:
            raise ParseError("SYNTAX")
        opts[key] = value
    return head.upper(), opts


def ensure_opts(opts, allowed, required=()):
    """Reject unknown and missing fields before touching arena state."""
    for key in required:
        if key not in opts:
            raise ParseError("ARG")
    for key in opts:
        if key not in allowed:
            raise ParseError("ARG")


def as_int(opts, key, low, high):
    """Fetch a required bounded integer option."""
    if key not in opts:
        raise ParseError("ARG")
    value = parse_int(opts[key])
    if value < low or value > high:
        raise ParseError("RANGE")
    return value


def as_choice(opts, key, choices, required=True):
    """Fetch a required (or optionally absent) controlled vocabulary token."""
    if key not in opts:
        if required:
            raise ParseError("ARG")
        return None
    value = opts[key]
    if value not in choices:
        raise ParseError("ARG")
    return value
