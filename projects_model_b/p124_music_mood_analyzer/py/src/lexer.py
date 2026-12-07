"""Line lexer: tokenizes stdin lines, decodes typed values, validates bounds."""

INT_LIMIT_DIGITS = 12


def tokenize(line):
    """Split a raw input line into whitespace-separated tokens."""
    return line.strip().split()


def decode_int_text(text):
    """Decode one textual integer without relying on library number parsers."""
    if text is None or len(text) == 0 or len(text) > INT_LIMIT_DIGITS + 1:
        return None
    start = 0
    negative = False
    if text[0] == "-":
        negative = True
        start = 1
    if start >= len(text):
        return None
    for ch in text[start:]:
        if ch < "0" or ch > "9":
            return None
    value = int(text[start:])
    return -value if negative else value


def to_pairs(tokens):
    """Convert `key=value` tokens into a dict, rejecting malformed pairs."""
    pairs = {}
    for token in tokens:
        if "=" not in token:
            return None
        key, _, value = token.partition("=")
        if len(key) == 0 or len(value) == 0:
            return None
        if key in pairs:
            return None
        pairs[key] = value
    return pairs


def reject_unknown(pairs, allowed):
    """Return True when every key belongs to the command's allowed set."""
    for key in pairs:
        if key not in allowed:
            return False
    return True


def read_int(pairs, name, lo, hi, required):
    """Read a bounded integer field as `(ok, value)`."""
    if name not in pairs:
        return (not required, 0)
    value = decode_int_text(pairs[name])
    if value is None or value < lo or value > hi:
        return (False, 0)
    return (True, value)


def read_token(pairs, name, allowed, required):
    """Read a canonical uppercase token field as `(ok, value)`."""
    if name not in pairs:
        return (not required, "")
    value = pairs[name]
    if value not in allowed:
        return (False, "")
    return (True, value)


def validate_id(value):
    """Accept 1..24 character identifiers made of letters, digits, underscore."""
    if len(value) < 1 or len(value) > 24:
        return False
    for ch in value:
        if ("0" <= ch <= "9") or ch == "_":
            continue
        if "a" <= ch <= "z" or "A" <= ch <= "Z":
            continue
        return False
    return True


def parse_command(line):
    """Parse a full command line into verb plus argument tokens."""
    tokens = tokenize(line)
    if len(tokens) == 0:
        return ("", [])
    return (tokens[0].upper(), tokens[1:])
