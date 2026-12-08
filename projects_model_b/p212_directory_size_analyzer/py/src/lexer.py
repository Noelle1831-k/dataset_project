"""Line tokenizer and typed argument decoders for the size analyzer CLI."""

ID_MAX = 32
PATH_MAX = 96
TIER_MAX = 16
BYTES_MAX = 2000000000000
FILES_MAX = 100000000
DEPTH_MAX = 64
LIMIT_MAX = 50


class ParseError(Exception):
    """Decoded failure carrying a stable ERR code and detail."""

    def __init__(self, code, detail):
        super().__init__(detail)
        self.code = code
        self.detail = detail


def tokenize(line):
    parts = line.strip().split()
    if not parts:
        raise ParseError("SYNTAX", "blank command")
    return parts[0].upper(), parts[1:]


def parse_pairs(tokens, allowed):
    pairs = {}
    for token in tokens:
        key, sep, raw = token.partition("=")
        if not sep or not key or not raw:
            raise ParseError("SYNTAX", "expected key=value")
        if key not in allowed:
            raise ParseError("SYNTAX", "unknown key " + key)
        if key in pairs:
            raise ParseError("DUP_KEY", "repeated key " + key)
        pairs[key] = raw
    return pairs


def to_int(raw, name, low, high):
    body = raw[1:] if raw[:1] in ("-", "+") else raw
    if not body or not all("0" <= ch <= "9" for ch in body):
        raise ParseError("BAD_ARG", name + " must be an integer")
    value = int(raw, 10)
    if value < low or value > high:
        raise ParseError("RANGE", name + " out of range")
    return value


def _ascii_alnum(ch):
    return "a" <= ch <= "z" or "A" <= ch <= "Z" or "0" <= ch <= "9"


def to_id(raw):
    if len(raw) < 1 or len(raw) > ID_MAX:
        raise ParseError("RANGE", "id length")
    for ch in raw:
        if not (_ascii_alnum(ch) or ch == "_" or ch == "-"):
            raise ParseError("BAD_ARG", "id charset")
    return raw


def to_path(raw):
    if len(raw) < 1 or len(raw) > PATH_MAX or raw[0] != "/":
        raise ParseError("BAD_ARG", "path must be absolute")
    for ch in raw:
        if ord(ch) < 33 or ord(ch) > 126:
            raise ParseError("BAD_ARG", "path charset")
    return raw


def to_tier(raw):
    if len(raw) < 1 or len(raw) > TIER_MAX:
        raise ParseError("RANGE", "tier length")
    for ch in raw:
        if not (("a" <= ch <= "z") or ("0" <= ch <= "9") or ch in "_-"):
            raise ParseError("BAD_ARG", "tier charset")
    return raw


def to_status(raw):
    if raw not in ("active", "archived"):
        raise ParseError("BAD_ARG", "status value")
    return raw


def to_choice(raw, name, choices):
    if raw not in choices:
        raise ParseError("BAD_ARG", name + " value")
    return raw
