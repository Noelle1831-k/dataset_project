"""Line tokenizer and typed field decoders for the space catalogue protocol."""

KINDS = ("STAR", "PLANET", "MOON", "COMET", "ASTEROID", "DWARF")
ID_MIN = 2
ID_MAX = 16
NAME_MAX = 20


class TokenError(Exception):
    """Raised when a raw line cannot be split into protocol tokens."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class FieldError(Exception):
    """Raised when a decoded token violates a numeric or lexical bound."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split one raw input line into uppercase command plus argument tokens."""
    text = line.strip()
    if not text:
        return None
    parts = text.split(" ")
    for part in parts:
        if part == "":
            raise TokenError("ERR SYNTAX")
    cmd = parts[0].upper()
    for ch in cmd:
        if not ("A" <= ch <= "Z"):
            raise TokenError("ERR SYNTAX")
    return cmd, parts[1:]


def decode_int(raw, low, high):
    """Decode a bounded decimal integer, rejecting signs and overflow."""
    if raw is None or raw == "":
        raise FieldError("ERR BAD_VALUE")
    if raw[0] in "+-":
        raise FieldError("ERR BAD_VALUE")
    if not raw.isdigit():
        raise FieldError("ERR BAD_VALUE")
    if len(raw) > 1 and raw[0] == "0":
        raise FieldError("ERR BAD_VALUE")
    value = int(raw)
    if value < low or value > high:
        raise FieldError("ERR BAD_VALUE")
    return value


def decode_id(raw):
    """Validate a body identifier and return it unchanged."""
    if raw is None or len(raw) < ID_MIN or len(raw) > ID_MAX:
        raise FieldError("ERR BAD_ID")
    if not ("A" <= raw[0] <= "Z"):
        raise FieldError("ERR BAD_ID")
    for ch in raw:
        if not (("A" <= ch <= "Z") or ("0" <= ch <= "9") or ch == "_"):
            raise FieldError("ERR BAD_ID")
    return raw


def decode_name(raw):
    """Validate a display name token (letters, digits, dash, underscore)."""
    if raw is None or len(raw) < 1 or len(raw) > NAME_MAX:
        raise FieldError("ERR BAD_NAME")
    for ch in raw:
        if not (("A" <= ch <= "Z") or ("a" <= ch <= "z") or
                ("0" <= ch <= "9") or ch == "-" or ch == "_"):
            raise FieldError("ERR BAD_NAME")
    return raw


def decode_kind(raw):
    """Decode a celestial kind token against the canonical enum."""
    if raw is None:
        raise FieldError("ERR BAD_KIND")
    upper = raw.upper()
    if upper not in KINDS:
        raise FieldError("ERR BAD_KIND")
    return upper


def decode_flag(raw):
    """Decode a 0/1 boolean flag token."""
    if raw == "0":
        return 0
    if raw == "1":
        return 1
    raise FieldError("ERR BAD_VALUE")
