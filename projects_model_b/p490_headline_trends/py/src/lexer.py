"""Line tokenizer and typed field decoders for the headline trend engine."""

ERR_SYNTAX = "SYNTAX"
ERR_BAD_ARG = "BAD_ARG"

CATEGORIES = ("politics", "business", "tech", "sports", "science", "culture")
SENT_OPS = ("lt", "le", "eq", "ne", "ge", "gt")
ORDERS = ("heat", "reads", "sent", "id")


def tokenize(line):
    """Split a raw line into a command verb plus key=value field tokens."""
    parts = line.strip().split()
    if not parts:
        return None, []
    verb = parts[0].upper()
    fields = []
    for token in parts[1:]:
        if "=" not in token:
            fields.append((token, None))
            continue
        key, value = token.split("=", 1)
        fields.append((key.lower(), value))
    return verb, fields


def collect(fields):
    """Build a dict of present fields, reporting the first malformed token."""
    out = {}
    for key, value in fields:
        if key == "" or value is None:
            return None, ERR_SYNTAX
        if key in out:
            return None, ERR_SYNTAX
        out[key] = value
    return out, None


def decode_int(raw):
    """Strict signed integer decode; returns (value, error)."""
    if raw is None or raw == "":
        return 0, ERR_BAD_ARG
    body = raw
    if body[0] in "+-":
        body = body[1:]
    if body == "" or not body.isdigit():
        return 0, ERR_BAD_ARG
    try:
        return int(raw, 10), None
    except ValueError:
        return 0, ERR_BAD_ARG


def decode_bounded(raw, low, high):
    """Decode an integer and enforce the inclusive range."""
    value, err = decode_int(raw)
    if err is not None:
        return 0, err
    if value < low or value > high:
        return 0, ERR_BAD_ARG
    return value, None


def decode_category(raw):
    """Decode a category token; empty or unknown categories are rejected."""
    if raw is None:
        return "", ERR_BAD_ARG
    text = raw.lower()
    if text not in CATEGORIES:
        return "", ERR_BAD_ARG
    return text, None


def decode_choice(raw, allowed):
    """Decode a token that must match one of the allowed literals."""
    if raw is None:
        return "", ERR_BAD_ARG
    text = raw.lower()
    if text not in allowed:
        return "", ERR_BAD_ARG
    return text, None


def require_keys(fields, required):
    """Ensure every required key is present before dispatch."""
    for key in required:
        if key not in fields:
            return ERR_SYNTAX
    return None
