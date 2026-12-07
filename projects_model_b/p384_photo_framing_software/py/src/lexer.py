"""Line tokenization and strict scalar decoding for the framing CLI."""

ID_MAX = 32
STYLE_NAMES = ("classic", "modern", "artistic")
EFFECT_NAMES = ("none", "shadow", "vignette")
UPDATE_FIELDS = ("style", "width", "border", "effect")


class LexError(Exception):
    """Carries a stable protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a protocol line into whitespace-delimited tokens."""
    return [part for part in line.strip().split() if part]


def decode_int(token, low, high):
    """Decode a base-10 integer and enforce inclusive bounds."""
    if not token or token[0] == "+":
        raise LexError("ARG")
    body = token[1:] if token.startswith("-") else token
    if not body or not body.isdigit():
        raise LexError("ARG")
    value = int(token, 10)
    if value < low or value > high:
        raise LexError("ARG")
    return value


def decode_id(token):
    """Validate a compact entity identifier."""
    if len(token) < 1 or len(token) > ID_MAX:
        raise LexError("ARG")
    for ch in token:
        if not (ch.isascii() and (ch.isalnum() or ch in "_-")):
            raise LexError("ARG")
    return token


def decode_choice(token, choices):
    """Case-fold a symbolic choice and return its canonical spelling."""
    lowered = token.lower()
    if lowered not in choices:
        raise LexError("ARG")
    return lowered


def split_pairs(tokens):
    """Decode key=value update clauses, rejecting duplicates."""
    pairs = []
    seen = set()
    for token in tokens:
        if "=" not in token:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        if key not in UPDATE_FIELDS or not value or key in seen:
            raise LexError("SYNTAX")
        seen.add(key)
        pairs.append((key, value))
    if not pairs:
        raise LexError("SYNTAX")
    return pairs


def decode_filter_clauses(tokens):
    """Parse filter clauses without evaluating them."""
    clauses = {}
    int_ranges = {
        "min_width": (0, 2000), "max_width": (0, 2000),
        "min_score": (0, 100000), "max_score": (0, 100000),
        "limit": (1, 1000),
    }
    for token in tokens:
        if "=" not in token:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        if not value or key in clauses:
            raise LexError("SYNTAX")
        if key in ("style", "effect", "sort"):
            clauses[key] = decode_choice(value, STYLE_NAMES if key == "style" else
                                         EFFECT_NAMES if key == "effect" else
                                         ("score", "width", "border", "id"))
        elif key in int_ranges:
            clauses[key] = decode_int(value, *int_ranges[key])
        else:
            raise LexError("ARG")
    return clauses
