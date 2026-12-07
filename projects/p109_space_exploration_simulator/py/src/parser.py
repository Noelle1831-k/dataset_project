"""Line tokenizer and strict integer/argument validation helpers."""

CLASS_NAMES = ("SCOUT", "CRUISER", "HAULER", "DREADNOUGHT")


def tokenize(line):
    """Split a raw stdin line into whitespace-separated tokens."""
    clean = line.replace("\t", " ").replace("\r", " ").strip()
    if not clean:
        return []
    parts = clean.split(" ")
    tokens = []
    for part in parts:
        if part != "":
            tokens.append(part)
    return tokens


def upper(token):
    """ASCII-only upper casing, deterministic across runtimes."""
    result = ""
    for ch in token:
        if "a" <= ch <= "z":
            result += chr(ord(ch) - 32)
        else:
            result += ch
    return result


def parse_int(token, low, high):
    """Parse a signed decimal integer inside [low, high]; None when invalid."""
    if token is None or token == "":
        return None
    digits = token
    negative = False
    if digits[0] == "-":
        negative = True
        digits = digits[1:]
    elif digits[0] == "+":
        digits = digits[1:]
    if digits == "":
        return None
    for ch in digits:
        if ch < "0" or ch > "9":
            return None
    value = 0
    for ch in digits:
        value = value * 10 + (ord(ch) - 48)
        if value > 100000000:
            return None
    if negative:
        value = -value
    if value < low or value > high:
        return None
    return value


def class_index(token):
    """Return the catalog index of a ship class token, or -1."""
    name = upper(token)
    idx = 0
    while idx < len(CLASS_NAMES):
        if CLASS_NAMES[idx] == name:
            return idx
        idx += 1
    return -1


def arity(tokens, expected):
    """True when the token count matches the expected command arity."""
    if len(tokens) != expected:
        return False
    return True
