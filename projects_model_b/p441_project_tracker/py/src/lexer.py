"""Line tokenizer plus typed argument decoders and bound checks."""

MAX_TOKEN_LEN = 64
MAX_WORD_LEN = 32


def tokenize(line):
    """Split one protocol line into an upper-case verb and a key/value dict."""
    parts = line.strip().split()
    if not parts:
        return None, {}, None
    verb = parts[0].upper()
    args = {}
    for token in parts[1:]:
        if "=" not in token:
            return verb, {}, "SYNTAX"
        key, _, value = token.partition("=")
        if not key or not value:
            return verb, {}, "ARG_MISSING"
        if len(token) > MAX_TOKEN_LEN:
            return verb, {}, "ARG_TOO_LONG"
        if key in args:
            return verb, {}, "ARG_DUPLICATE"
        args[key] = value
    return verb, args, None


def parse_int(text, low, high):
    """Parse a signed decimal literal inside an inclusive integer range."""
    if not text:
        return None
    body = text
    if body[0] in "+-":
        body = body[1:]
    if not body or not body.isdigit():
        return None
    value = int(text, 10)
    if value < low or value > high:
        return None
    return value


def parse_word(text, max_len=MAX_WORD_LEN):
    """Accept a short identifier made of letters, digits, '_' and '-'."""
    if not text or len(text) > max_len:
        return None
    for ch in text:
        if not (ch.isalnum() or ch == "_" or ch == "-"):
            return None
    return text


def require_keys(args, required, optional=()):
    """Check required/unknown keys; return an ERR code or None."""
    for key in args:
        if key not in required and key not in optional:
            return "ARG_UNKNOWN"
    for key in required:
        if key not in args:
            return "ARG_MISSING"
    return None
