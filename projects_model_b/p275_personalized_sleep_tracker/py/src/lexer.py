"""Line tokenizer and strict scalar decoders for the sleep protocol."""
ERR_SYNTAX = "ERR SYNTAX"
ERR_FIELD = "ERR FIELD"
ERR_RANGE = "ERR RANGE"

class ParseError(Exception):
    """A recoverable protocol error carrying its canonical ERR code."""
    pass

def tokenize(line):
    """Split a non-blank line into an upper-case command and key/value pairs."""
    parts = line.strip().split()
    if not parts:
        raise ParseError(ERR_SYNTAX)
    cmd = parts[0].upper()
    pairs = {}
    for part in parts[1:]:
        if part.count("=") != 1:
            raise ParseError(ERR_SYNTAX)
        key, val = part.split("=")
        if not key or not val or key in pairs or not all(c.isalnum() or c == "_" for c in key):
            raise ParseError(ERR_SYNTAX)
        pairs[key] = val
    return cmd, pairs

def decode_int(text):
    """Decode a non-negative decimal integer without sign laxity."""
    if not text or len(text) > 12 or not text.isdigit():
        raise ParseError(ERR_RANGE)
    return int(text)

def range_int(text, low, high):
    """Decode an integer and enforce inclusive bounds."""
    value = decode_int(text)
    if value < low or value > high:
        raise ParseError(ERR_RANGE)
    return value

def require(pairs, required, allowed):
    """Validate key presence and reject unknown fields."""
    for key in pairs:
        if key not in allowed:
            raise ParseError(ERR_FIELD)
    for key in required:
        if key not in pairs:
            raise ParseError(ERR_SYNTAX)

def decode_user(text):
    """Decode and validate the compact profile identifier."""
    if not 1 <= len(text) <= 16 or not all(c.isalnum() or c == "_" for c in text):
        raise ParseError(ERR_RANGE)
    return text
