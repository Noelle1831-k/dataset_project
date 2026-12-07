"""Token decoding and bounds validation for the Jigsaw Mania protocol."""
import re

MAX_ID = 24
ID_RE = re.compile(r"^[A-Za-z0-9_-]{1,24}$")
UINT_LIMIT = 1000000000


class ProtocolError(Exception):
    """A recoverable protocol error carrying a stable diagnostic code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def fail(code):
    raise ProtocolError(code)


def tokenize(line):
    """Split a raw line into an upper-case verb and its argument tokens."""
    parts = line.strip().split()
    if not parts:
        fail("SYNTAX")
    return parts[0].upper(), parts[1:]


def decode_id(raw):
    """Validate and return a compact board identifier."""
    if not ID_RE.match(raw):
        fail("ARG")
    return raw


def decode_uint(raw, low=0, high=UINT_LIMIT):
    """Decode a base-10 unsigned integer within inclusive bounds."""
    if not raw.isdigit():
        fail("ARG")
    value = int(raw, 10)
    if value < low or value > high:
        fail("RANGE")
    return value


def decode_key_values(tokens, allowed):
    """Decode key=value tokens, rejecting unknown, duplicate or missing keys."""
    result = {}
    for token in tokens:
        if token.count("=") != 1:
            fail("SYNTAX")
        key, raw = token.split("=", 1)
        key = key.lower()
        if key not in allowed or key in result or raw == "":
            fail("ARG")
        result[key] = raw
    if not result:
        fail("ARG")
    return result


def decode_filters(tokens):
    """Decode FILTER criteria with typed values and numeric pair ordering."""
    allowed = {"difficulty", "status", "min_pieces", "max_pieces"}
    raw = decode_key_values(tokens, allowed) if tokens else {}
    out = {}
    if "difficulty" in raw:
        out["difficulty"] = decode_uint(raw["difficulty"], 1, 5)
    if "status" in raw:
        status = raw["status"].lower()
        if status not in ("active", "complete"):
            fail("ARG")
        out["status"] = status
    if "min_pieces" in raw:
        out["min_pieces"] = decode_uint(raw["min_pieces"], 4, 1000)
    if "max_pieces" in raw:
        out["max_pieces"] = decode_uint(raw["max_pieces"], 4, 1000)
    if out.get("min_pieces", 0) > out.get("max_pieces", 1000):
        fail("RANGE")
    return out
