"""Line tokenization, key=value decoding, and integer range validation."""

MAX_TOKENS = 24


def tokenize(line):
    """Return (command, args, error) for one non-blank input line."""
    parts = line.split()
    if not parts:
        return None, None, "EMPTY"
    command = parts[0].upper()
    if len(parts) - 1 > MAX_TOKENS:
        return None, None, "BAD_ARG"
    args = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            return None, None, "BAD_ARG"
        key, value = token.split("=")
        if not key or not value:
            return None, None, "BAD_ARG"
        key = key.lower()
        if key in args:
            return None, None, "BAD_ARG"
        args[key] = value
    return command, args, None


def parse_nonneg(text, low=0, high=10**9):
    """Parse a base-10 non-negative integer inside inclusive bounds."""
    if text is None or text == "":
        return None
    for char in text:
        if char < "0" or char > "9":
            return None
    value = int(text)
    if value < low or value > high:
        return None
    return value


def decode_int(args, key, required=False, default=0, low=0, high=10**9):
    """Decode one optional or required integer argument."""
    if key not in args:
        return None if required else default
    return parse_nonneg(args[key], low, high)


def only_keys(args, allowed):
    """True when every supplied argument key is in the allowed set."""
    for key in args:
        if key not in allowed:
            return False
    return True
