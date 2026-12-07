"""Protocol lexer: whitespace tokens, strict key=value pairs, command schemas."""

MAX_TOKENS = 10
MAX_TOKEN_LEN = 32
MAX_ID_LEN = 12
ID_EXTRA = "_-"

INT_BOUNDS = {
    "maxhp": (10, 1000),
    "focus": (1, 200),
    "tier": (1, 5),
    "reward": (10, 900),
    "cost": (1, 25),
    "n": (1, 1000),
    "minreward": (0, 900),
    "k": (0, 1000),
}
WORD_VALUES = {
    "state": ("LOCKED", "OPEN", "SOLVED"),
    "sort": ("id", "reward", "tier"),
}
SCHEMAS = {
    "INIT": ([], ["maxhp", "focus"]),
    "ROOM": (["id", "tier", "reward", "cost"], []),
    "ENTER": (["room"], []),
    "HINT": (["room"], []),
    "SOLVE": (["room"], []),
    "ROLLBACK": (["n"], []),
    "FILTER": ([], ["state", "tier", "minreward", "id", "sort", "k"]),
    "STATS": ([], []),
    "EXIT": ([], []),
    "QUIT": ([], []),
}


def is_digit_text(text):
    """Return True when text is a plain non-negative decimal literal."""
    if not text or len(text) > 9:
        return False
    for ch in text:
        if ch < "0" or ch > "9":
            return False
    return True


def decode_int(text):
    """Decode a bounded decimal literal, or None when malformed."""
    if not is_digit_text(text):
        return None
    return int(text)


def valid_id(text):
    """Accept short alphanumeric identifiers with dash/underscore."""
    if not text or len(text) > MAX_ID_LEN:
        return False
    for ch in text:
        if ch.isalnum() and ch.isascii():
            continue
        if ch in ID_EXTRA:
            continue
        return False
    return True


def _syntax(detail):
    return "ERR SYNTAX " + detail


def parse_line(line):
    """Split a raw line into {cmd, args} or {error} without touching game state."""
    tokens = line.split()
    if not tokens:
        return None
    if len(tokens) > MAX_TOKENS:
        return {"error": _syntax("too_many_tokens")}
    head = tokens[0]
    if len(head) > MAX_TOKEN_LEN or not head.isalpha() or not head.isascii():
        return {"error": _syntax("bad_token")}
    args = {}
    for token in tokens[1:]:
        if len(token) > MAX_TOKEN_LEN or token.count("=") != 1:
            return {"error": _syntax("bad_token")}
        key, value = token.split("=")
        if not key or not value or not key.isalpha() or not key.islower() or not key.isascii():
            return {"error": _syntax("bad_token")}
        if key in args:
            return {"error": _syntax("dup_key=" + key)}
        args[key] = value
    return {"cmd": head.upper(), "args": args}


def validate_args(cmd, args):
    """Check key membership, typing and numeric bounds for a known command."""
    schema = SCHEMAS.get(cmd)
    if schema is None:
        return _syntax("unknown_cmd=" + cmd)
    required, optional = schema
    allowed = set(required) | set(optional)
    for key in args:
        if key not in allowed:
            if key in INT_BOUNDS or key in WORD_VALUES or key in ("id", "room"):
                return _syntax("extra_arg")
            return _syntax("unknown_key=" + key)
    for key in required:
        if key not in args:
            return _syntax("missing_key=" + key)
    for key, value in args.items():
        if key in ("id", "room"):
            if not valid_id(value):
                return "ERR ARG " + key
        elif key in WORD_VALUES:
            if value not in WORD_VALUES[key]:
                return "ERR ARG " + key
        else:
            lo, hi = INT_BOUNDS[key]
            number = decode_int(value)
            if number is None or number < lo or number > hi:
                return "ERR ARG " + key
    return None


def arg_int(args, key, fallback):
    """Read a validated integer argument with a default."""
    if key not in args:
        return fallback
    return decode_int(args[key])
