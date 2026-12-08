"""Line tokenization and strict field decoding for Shape Shifter."""

SHAPE_ALIASES = {"S": "SQUARE", "T": "TRIANGLE", "C": "CIRCLE"}
FULL_SHAPES = ("SQUARE", "TRIANGLE", "CIRCLE")


class LexError(Exception):
    """A recoverable syntax error carrying a protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_line(line):
    """Return an uppercase command and its raw field tokens."""
    parts = line.strip().split()
    if not parts:
        return "", []
    return parts[0].upper(), parts[1:]


def parse_pairs(tokens):
    """Decode unique key=value tokens into a lowercase-keyed dictionary."""
    pairs = {}
    for token in tokens:
        if "=" not in token:
            raise LexError("ARG")
        key, value = token.split("=", 1)
        if not key or not value or not key.replace("_", "").isalnum():
            raise LexError("ARG")
        key = key.lower()
        if key in pairs:
            raise LexError("ARG")
        pairs[key] = value
    return pairs


def check_keys(pairs, required, optional=()):
    """Validate required and allowed field names."""
    allowed = set(required) | set(optional)
    for key in pairs:
        if key not in allowed:
            raise LexError("ARG")
    for key in required:
        if key not in pairs:
            raise LexError("ARG")


def parse_int(raw, low, high):
    """Parse a strict base-10 integer inside an inclusive range."""
    if not raw or raw in ("+", "-"):
        raise LexError("ARG")
    body = raw[1:] if raw[0] == "-" else raw
    if not body or not body.isdigit():
        raise LexError("ARG")
    value = int(raw)
    if value < low or value > high:
        raise LexError("ARG")
    return value


def parse_shape(raw):
    """Canonicalize a short or full shape name."""
    name = raw.upper()
    if name in SHAPE_ALIASES:
        return SHAPE_ALIASES[name]
    if name in FULL_SHAPES:
        return name
    raise LexError("SHAPE")


def decode_pattern(raw, rows, cols):
    """Decode comma-separated target cells into shape/rotation tuples."""
    cells = raw.split(",")
    if len(cells) != rows * cols:
        raise LexError("ARG")
    decoded = []
    for cell in cells:
        if cell == ".":
            decoded.append((None, 0))
            continue
        if len(cell) != 2 or cell[0].upper() not in SHAPE_ALIASES:
            raise LexError("PATTERN")
        if cell[1] not in "0123":
            raise LexError("PATTERN")
        decoded.append((SHAPE_ALIASES[cell[0].upper()], int(cell[1])))
    return decoded
