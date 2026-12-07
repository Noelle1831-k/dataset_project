"""Line tokenizer and scalar decoders with explicit bounds checks."""
STOP = {"EXIT", "QUIT"}

def tokenize(line):
    """Split a command line into non-empty tokens."""
    return [part for part in line.strip().split() if part]

def parse_int(token, low, high):
    """Decode one bounded integer, returning None on any violation."""
    try:
        value = int(token, 10)
    except (TypeError, ValueError):
        return None
    if value < low or value > high:
        return None
    return value

def valid_id(token):
    """Validate a short portable entity identifier."""
    if len(token) < 1 or len(token) > 32:
        return False
    return all(ch.isalnum() or ch == "_" for ch in token)

def command_of(tokens):
    """Return the canonical command word, or None for empty input."""
    if not tokens:
        return None
    return tokens[0].upper()

def exact_arity(tokens, count):
    """True when the token count matches the command contract."""
    return len(tokens) == count
