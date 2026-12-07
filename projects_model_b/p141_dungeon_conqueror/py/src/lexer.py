"""Line lexer: splitting, key=value decoding and numeric validation."""

SEP = " "


def tokenize(line):
    """Split a raw protocol line into whitespace separated tokens."""
    parts = line.strip().split(SEP)
    return [p for p in parts if p != ""]


def split_verb(tokens):
    """Return (verb, rest) with the verb uppercased, or (None, []) on empty input."""
    if len(tokens) == 0:
        return None, []
    return tokens[0].upper(), tokens[1:]


def parse_pairs(args):
    """Decode key=value tokens into a dict; return (pairs, error)."""
    pairs = {}
    for tok in args:
        if "=" not in tok:
            return None, "SYNTAX"
        key, _, raw = tok.partition("=")
        if key == "" or raw == "":
            return None, "SYNTAX"
        key = key.lower()
        if key in pairs:
            return None, "SYNTAX"
        pairs[key] = raw
    return pairs, None


def as_int(raw):
    """Strict decimal integer decoder; returns (value, error)."""
    if raw is None:
        return 0, "ARG"
    text = raw[1:] if raw[:1] in ("-", "+") else raw
    if text == "" or not all(ch.isdigit() for ch in text):
        return 0, "ARG"
    try:
        value = int(raw)
    except ValueError:
        return 0, "ARG"
    return value, None


def as_upper(raw):
    """Uppercase enum decoder; returns (value, error)."""
    if raw is None or raw == "":
        return "", "ARG"
    return raw.upper(), None


def in_range(value, low, high):
    """Inclusive range guard used by every numeric field."""
    return low <= value <= high


def check_keys(pairs, allowed):
    """Reject any key that the command does not declare as allowed."""
    for key in pairs.keys():
        if key not in allowed:
            return False
    return True


def require_keys(pairs, required):
    """Ensure every required key is present."""
    for key in required:
        if key not in pairs:
            return False
    return True
