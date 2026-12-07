"""Tokenizer and typed field decoders for the dice CLI protocol."""
MAX_KEY = 24
DIGITS = "0123456789"

def tokenize(line):
    """Split a raw input line into an upper-case command and key/value pairs."""
    text = line.strip()
    if not text:
        return None, "ERR SYNTAX"
    parts = text.split()
    cmd = parts[0].upper()
    args = []
    for raw in parts[1:]:
        if raw.count("=") != 1:
            return None, "ERR SYNTAX"
        key, val = raw.split("=", 1)
        if not key or not val or len(key) > MAX_KEY:
            return None, "ERR SYNTAX"
        if not key.isascii() or not key.isalpha():
            return None, "ERR SYNTAX"
        args.append((key.lower(), val))
    seen = set()
    for key, _ in args:
        if key in seen:
            return None, "ERR ARG"
        seen.add(key)
    return {"cmd": cmd, "args": args}, None

def decode_uint(raw, lo, hi):
    """Decode a non-negative ASCII integer inside an inclusive range."""
    if not raw:
        return None, "ERR SYNTAX"
    for ch in raw:
        if ch not in DIGITS:
            return None, "ERR SYNTAX"
    value = int(raw)
    if value < lo or value > hi:
        return None, "ERR RANGE"
    return value, None

def collect(args, spec, defaults):
    """Merge validated arguments over defaults; returns (values, error)."""
    values = dict(defaults)
    for key, raw in args:
        if key not in spec:
            return None, "ERR ARG"
        lo, hi = spec[key]
        value, err = decode_uint(raw, lo, hi)
        if err is not None:
            return None, err
        values[key] = value
    return values, None

def reject_keys(args, allowed):
    """Reject keys that a command does not accept."""
    for key, _ in args:
        if key not in allowed:
            return "ERR ARG"
    return None
