"""Line tokeniser and typed argument decoders for the predictor protocol."""

MAX_ID_LEN = 16
MAX_TARGET_LEN = 12
MAX_FEATURES = 8


def tokenize(line):
    """Split a raw input line into whitespace tokens."""
    return line.strip().split()


def parse_pairs(tokens):
    """Turn key=value tokens into an ordered list of pairs, or None."""
    pairs = []
    for tok in tokens:
        if tok.count("=") != 1:
            return None
        key, _, value = tok.partition("=")
        if not key or not value:
            return None
        pairs.append((key, value))
    return pairs


def pair_map(pairs):
    """Build a dict from decoded pairs; duplicate keys collapse to the last."""
    out = {}
    for key, value in pairs:
        out[key] = value
    return out


def _clean_int(text):
    body = text[1:] if text.startswith("-") else text
    if not body or len(body) > 12 or not body.isdigit():
        return None
    return int(text)


def parse_int(text, low, high):
    """Decode an integer inside [low, high]; None on syntax or bounds failure."""
    value = _clean_int(text)
    if value is None or value < low or value > high:
        return None
    return value


def valid_ident(text, limit):
    """Accept a compact identifier of alphanumerics, dash and underscore."""
    if not text or len(text) > limit:
        return False
    if not text[0].isalnum():
        return False
    for ch in text:
        if not (ch.isalnum() or ch == "_" or ch == "-"):
            return False
    return True


def parse_id(text):
    """Validate a dataset identifier."""
    return text if valid_ident(text, MAX_ID_LEN) else None


def parse_target(text):
    """Validate a target-variable label."""
    return text if valid_ident(text, MAX_TARGET_LEN) else None


def parse_row(text):
    """Decode a comma separated feature vector, 1..8 values in [-1000,1000]."""
    parts = text.split(",")
    if len(parts) < 1 or len(parts) > MAX_FEATURES:
        return None
    values = []
    for part in parts:
        val = parse_int(part, -1000, 1000)
        if val is None:
            return None
        values.append(val)
    return values


def command_of(tokens):
    """Return the uppercased command verb of a token list."""
    return tokens[0].upper() if tokens else ""


def expect_keys(args, required):
    """Check that the argument map has exactly the required key set."""
    if args is None or set(args.keys()) != set(required):
        return False
    return True
