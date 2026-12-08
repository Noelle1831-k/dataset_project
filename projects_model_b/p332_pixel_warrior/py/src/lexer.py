"""Tokenizer and typed argument decoding for the Pixel Warrior line protocol."""

MAX_POWER = 999
MAX_LEVEL = 5
MAX_EID = 64
MAX_LIMIT = 64
MAX_STEPS = 64
MAX_HP_FILTER = 10000


def tokenize(line):
    """Split a raw protocol line into whitespace tokens."""
    return line.strip().split()


def decode_pairs(tokens):
    """Decode key=value tokens into a dict, or return a syntax error."""
    args = {}
    for token in tokens:
        key, sep, value = token.partition("=")
        if not sep or not key or not value or key in args:
            return None, "BAD_SYNTAX"
        args[key] = value
    return args, None


def parse_int(raw, low, high):
    """Parse a strict decimal integer inside inclusive bounds."""
    if raw is None or raw == "":
        return None
    body = raw[1:] if raw[0] == "-" else raw
    if not body or not body.isdigit():
        return None
    value = int(raw)
    if value < low or value > high:
        return None
    return value


def is_word(raw):
    """True when raw consists only of ASCII letters."""
    if not raw:
        return False
    for ch in raw:
        if not ("a" <= ch <= "z" or "A" <= ch <= "Z"):
            return False
    return True


def split_command(line):
    """Return (command, args, error) for one protocol line."""
    tokens = tokenize(line)
    if not tokens:
        return "", {}, "EMPTY"
    cmd = tokens[0].upper()
    if not is_word(cmd):
        return cmd, {}, "BAD_SYNTAX"
    if len(tokens) == 1:
        return cmd, {}, None
    args, err = decode_pairs(tokens[1:])
    if err is not None:
        return cmd, {}, err
    return cmd, args, None


def exactly(args, required, optional=()):
    """Validate an argument key set against the allowed whitelist."""
    if not set(required) <= set(args):
        return False
    return set(args) <= set(required) | set(optional)
