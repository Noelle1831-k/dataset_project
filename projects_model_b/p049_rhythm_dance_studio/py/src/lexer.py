"""Line tokenizer: raw line splitting plus typed field decoding and bounds."""

STYLES = ("JAZZ", "HIPHOP", "BALLET", "SALSA", "TAP")
FIELDS = ("LEVEL", "FEE", "ENROLLED", "RATING")
ARITY = {"REGISTER": 4, "UPDATE": 3, "REMOVE": 1, "ROLLBACK": 1,
         "FILTER": 3, "LEADERBOARD": 1, "REPORT": 0, "EXIT": 0, "QUIT": 0}


def split_line(raw):
    """Split one raw CLI line into whitespace delimited tokens."""
    return raw.strip().split()


def is_digits(token):
    """Return True only for a non-empty run of ASCII decimal digits."""
    if not token:
        return False
    for ch in token:
        if ch < "0" or ch > "9":
            return False
    return True


def parse_int(token, low, high):
    """Decode a bounded non-negative integer; return (ok, code, value)."""
    if not is_digits(token):
        return (False, "ARG_TYPE", 0)
    value = int(token)
    if value < low or value > high:
        return (False, "ARG_RANGE", 0)
    return (True, "", value)


def valid_id(token):
    """Validate the entity identifier alphabet and length."""
    if len(token) < 1 or len(token) > 16:
        return False
    for ch in token:
        allowed = "a" <= ch <= "z" or "A" <= ch <= "Z"
        allowed = allowed or "0" <= ch <= "9" or ch == "_"
        if not allowed:
            return False
    return True


def decode(tokens):
    """Validate command name and arity; return (ok, code, cmd, args)."""
    cmd = tokens[0].upper()
    if cmd not in ARITY:
        return (False, "UNKNOWN_CMD", cmd, [])
    args = tokens[1:]
    if len(args) != ARITY[cmd]:
        return (False, "SYNTAX", cmd, [])
    return (True, "", cmd, args)
