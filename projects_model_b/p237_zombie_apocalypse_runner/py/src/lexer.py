"""Lexical decoding, schema lookup and typed bound checks for the runner CLI."""

COMMANDS = (
    "DEPLOY", "TICK", "RESTOCK", "ENGAGE", "ROLLBACK", "FILTER", "REPORT", "INSPECT",
    "EXIT", "QUIT",
)

SCHEMA = {
    "DEPLOY": (("runner", "class", "pace", "health"), ()),
    "TICK": (("n",), ()),
    "RESTOCK": (("runner", "units"), ()),
    "ENGAGE": (("runner", "zombies"), ()),
    "ROLLBACK": (("steps",), ()),
    "FILTER": ((), ("class", "status", "min_dist", "min_score", "top")),
    "REPORT": ((), ("top",)),
    "INSPECT": (("runner",), ()),
}

CLASSES = ("TRACEUR", "GUNNER", "MEDIC", "SCAV")
STATUSES = ("ACTIVE", "DOWNED", "EXTRACTED")
INT_BOUNDS = {
    "pace": (1, 10), "health": (1, 100), "n": (1, 200), "units": (1, 100),
    "zombies": (1, 40), "steps": (1, 32), "min_dist": (0, 100000),
    "min_score": (0, 1000000), "top": (1, 10),
}


def is_identifier(text):
    """Accept short lower-case runner ids such as `r_07`."""
    if not 1 <= len(text) <= 16:
        return False
    if not ("a" <= text[0] <= "z"):
        return False
    for ch in text:
        if not (("a" <= ch <= "z") or ch.isdigit() or ch in "_-"):
            return False
    return True


def split_pairs(tokens):
    """Split `key=value` tokens, rejecting malformed or duplicated pairs."""
    pairs = {}
    for token in tokens:
        if token.count("=") != 1:
            return None, "SYNTAX"
        key, raw = token.split("=")
        if not key or not raw or key in pairs:
            return None, "SYNTAX"
        pairs[key] = raw
    return pairs, None


def decode_int(raw, lo, hi):
    """Decode a bounded non-negative integer, or return None."""
    if not raw.isdigit() or len(raw) > 9:
        return None
    value = int(raw)
    if value < lo or value > hi:
        return None
    return value


def decode_values(pairs):
    """Convert raw token strings into typed arguments; bounds enforced here."""
    args = {}
    for key, raw in pairs.items():
        if key == "runner":
            if not is_identifier(raw):
                return None, "BAD_ARG"
            args[key] = raw
        elif key == "class":
            if raw not in CLASSES:
                return None, "BAD_ARG"
            args[key] = raw
        elif key == "status":
            if raw not in STATUSES:
                return None, "BAD_ARG"
            args[key] = raw
        else:
            bounds = INT_BOUNDS.get(key)
            if bounds is None:
                return None, "UNKNOWN_KEY"
            value = decode_int(raw, bounds[0], bounds[1])
            if value is None:
                return None, "BAD_ARG"
            args[key] = value
    return args, None


def decode_command(line):
    """Return `(command, typed_args, error_code)` for one raw input line."""
    tokens = line.split()
    if not tokens:
        return None, None, "SYNTAX"
    command = tokens[0].upper()
    if command in ("EXIT", "QUIT"):
        if len(tokens) != 1:
            return None, None, "SYNTAX"
        return command, {}, None
    if command not in SCHEMA:
        return None, None, "UNKNOWN_COMMAND"
    required, optional = SCHEMA[command]
    pairs, err = split_pairs(tokens[1:])
    if err is not None:
        return None, None, err
    allowed = set(required) | set(optional)
    for key in pairs:
        if key not in allowed:
            return None, None, "UNKNOWN_KEY"
    for key in required:
        if key not in pairs:
            return None, None, "MISSING_ARG"
    args, err = decode_values(pairs)
    if err is not None:
        return None, None, err
    return command, args, None
