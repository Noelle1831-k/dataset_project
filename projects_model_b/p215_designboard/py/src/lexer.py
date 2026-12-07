"""Line tokenizer plus typed decoders used by every DesignBoard command."""

MAX_TOKEN = 64
MAX_ID = 16
MAX_NOTE = 40
INT_MIN = -100000
INT_MAX = 100000


class LexError(Exception):
    """Carries a protocol error code such as BAD_ARG or SYNTAX."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def is_ascii_alnum(ch):
    """True only for ASCII letters and digits, keeping parity with C."""
    return ("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9")


def tokenize(line):
    """Split a raw line into (command, key/value dict); None on blank input."""
    text = line.strip()
    if not text:
        return None
    if len(text) > 2048:
        raise LexError("SYNTAX")
    parts = text.split()
    cmd = parts[0].upper()
    if not cmd or len(cmd) > 16:
        raise LexError("SYNTAX")
    for ch in cmd:
        if not ("A" <= ch <= "Z"):
            raise LexError("SYNTAX")
    pairs = {}
    for item in parts[1:]:
        if "=" not in item:
            raise LexError("SYNTAX")
        key, _, val = item.partition("=")
        if not key or not val or len(val) > MAX_TOKEN:
            raise LexError("SYNTAX")
        if key in pairs:
            raise LexError("SYNTAX")
        pairs[key] = val
    return cmd, pairs


def decode_int(text, lo=INT_MIN, hi=INT_MAX):
    """Parse an optional-sign integer within [lo, hi] or raise BAD_NUM."""
    body = text[1:] if text and text[0] in "+-" else text
    if not body or len(body) > 9:
        raise LexError("BAD_NUM")
    for ch in body:
        if not ("0" <= ch <= "9"):
            raise LexError("BAD_NUM")
    value = int(text)
    if value < lo or value > hi:
        raise LexError("BAD_NUM")
    return value


def decode_ints(text, count):
    """Parse exactly `count` comma separated integers."""
    parts = text.split(",")
    if len(parts) != count:
        raise LexError("BAD_ARG")
    return [decode_int(part) for part in parts]


def decode_id(text):
    """Validate a 1..16 character element identifier."""
    if not (1 <= len(text) <= MAX_ID):
        raise LexError("BAD_ARG")
    for ch in text:
        if not (is_ascii_alnum(ch) or ch in "_-"):
            raise LexError("BAD_ARG")
    return text


def decode_note(text):
    """Validate a short single-token note."""
    if not text or len(text) > MAX_NOTE:
        raise LexError("BAD_ARG")
    for ch in text:
        if not (is_ascii_alnum(ch) or ch in "_-."):
            raise LexError("BAD_ARG")
    return text


def decode_enum(text, allowed):
    """Return the token when it belongs to a closed vocabulary."""
    if text not in allowed:
        raise LexError("BAD_ARG")
    return text


def require_key(pairs, key):
    """Fetch a mandatory argument or fail with BAD_ARG."""
    if key not in pairs:
        raise LexError("BAD_ARG")
    return pairs[key]


def reject_extra(pairs, allowed):
    """Reject unknown keys so typos never silently change state."""
    for key in pairs:
        if key not in allowed:
            raise LexError("BAD_ARG")
