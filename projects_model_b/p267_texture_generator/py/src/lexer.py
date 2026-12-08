"""Line tokenizer plus typed numeric/token decoders and syntax validators."""

MAX_TOKENS = 32
MAX_INT_DIGITS = 12
MODE_TABLES = {
    "blend": ("NORMAL", "ADD", "MULTIPLY", "OVERLAY"),
    "tiling": ("CLAMP", "SEAMLESS"),
    "order": ("ASC", "DESC"),
    "sort": ("ID", "CONTRAST", "SCALE", "SEED", "OCTAVES"),
    "key": ("CONTRAST", "SCALE", "OCTAVES", "SEED"),
    "mode": ("ALL",),
}

BOUNDS = {
    "seed": (0, 65535),
    "scale": (1, 64),
    "octaves": (1, 8),
    "contrast": (0, 100),
    "min_contrast": (0, 100),
    "max_contrast": (0, 100),
    "limit": (1, 500),
    "top": (1, 50),
    "steps": (1, 50),
}

COMMAND_KEYS = {
    "DEFINE": ("id", "seed", "scale", "octaves", "contrast", "blend", "tiling"),
    "UPDATE": ("id", "seed", "scale", "octaves", "contrast", "blend", "tiling"),
    "REMOVE": ("id",),
    "FILTER": ("blend", "tiling", "min_contrast", "max_contrast", "sort", "order", "limit"),
    "LEADERBOARD": ("key", "top"),
    "REPORT": ("id", "mode"),
    "ROLLBACK": ("steps",),
}


def tokenize(line):
    """Split one protocol line into whitespace-separated tokens (capped)."""
    raw = line.strip()
    if raw == "":
        return []
    return raw.split()[:MAX_TOKENS]


def is_ident(tok):
    """Identifier: 1..24 chars over [a-z0-9_], never starting with a digit."""
    if tok is None or len(tok) < 1 or len(tok) > 24:
        return False
    if not ("a" <= tok[0] <= "z"):
        return False
    for ch in tok:
        if not ("a" <= ch <= "z" or "0" <= ch <= "9" or ch == "_"):
            return False
    return True


def to_int(text):
    """Strict base-10 decoder: optional '-' then 1..12 ASCII digits only."""
    if text is None or text == "":
        return None
    body = text[1:] if text[0] == "-" else text
    if body == "" or len(body) > MAX_INT_DIGITS:
        return None
    for ch in body:
        if not ("0" <= ch <= "9"):
            return None
    return -int(body) if text[0] == "-" else int(body)


def parse_pairs(tokens):
    """Decode `key=value` tokens; reject malformed or repeated keys."""
    pairs = {}
    for tok in tokens:
        eq = tok.find("=")
        if eq <= 0 or eq == len(tok) - 1:
            return None, "SYNTAX"
        key = tok[:eq]
        val = tok[eq + 1:]
        if "=" in val or not key.islower():
            return None, "SYNTAX"
        if key in pairs:
            return None, "ARG"
        pairs[key] = val
    return pairs, None


def check_keys(cmd, pairs):
    """Reject a command name or an argument key outside the declared table."""
    allowed = COMMAND_KEYS.get(cmd)
    if allowed is None:
        return "SYNTAX"
    for key in pairs:
        if key not in allowed:
            return "SYNTAX"
    return None


def in_bounds(name, value):
    """Range test for a numeric field declared in BOUNDS."""
    lo, hi = BOUNDS[name]
    return lo <= value <= hi


def decode_int(name, raw):
    """Typed decode plus range check for one declared integer field."""
    value = to_int(raw)
    if value is None:
        return None, "ARG"
    if not in_bounds(name, value):
        return None, "BOUNDS"
    return value, None


def decode_mode(name, raw):
    """Case-insensitive lookup into one of the declared mode tables."""
    table = MODE_TABLES[name]
    upper = raw.upper()
    if upper in table:
        return upper, None
    return None, "ARG"
