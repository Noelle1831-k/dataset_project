"""Line tokenizer and typed token decoders for the palette CLI."""

ARITY = {
    "CREATE": 1,
    "ADD": 3,
    "UPDATE": 3,
    "REMOVE": 2,
    "FILTER": 3,
    "PALETTE": 2,
    "ROLLBACK": 2,
    "EXIT": 0,
    "QUIT": 0,
}


def tokenize(line):
    """Split a trimmed input line into whitespace-delimited tokens."""
    return line.split()


def decode_project(token):
    """Validate and return a project identifier, or None."""
    if not 1 <= len(token) <= 16:
        return None
    for ch in token:
        if not (ch.isascii() and (ch.isalnum() or ch in "_-")):
            return None
    return token


def decode_hex(token):
    """Normalize a six-digit RGB token to uppercase, or return None."""
    if len(token) != 6:
        return None
    for ch in token:
        if ch not in "0123456789abcdefABCDEF":
            return None
    return token.upper()


def decode_uint(token, low, high):
    """Decode a bounded ASCII unsigned decimal integer, or return None."""
    if not token or len(token) > 9:
        return None
    for ch in token:
        if ch < "0" or ch > "9":
            return None
    value = int(token)
    if value < low or value > high:
        return None
    return value


def decode_bucket(token):
    """Decode '*' as the wildcard bucket (-1), otherwise 0..15."""
    if token == "*":
        return -1
    return decode_uint(token, 0, 15)


def parse_command(line):
    """Return (command, args, error_code) for one non-blank line."""
    tokens = tokenize(line)
    if not tokens:
        return None, [], "EMPTY"
    command = tokens[0].upper()
    if command not in ARITY:
        return None, [], "UNKNOWN"
    if len(tokens) - 1 != ARITY[command]:
        return None, [], "SYNTAX"
    return command, tokens[1:], None
