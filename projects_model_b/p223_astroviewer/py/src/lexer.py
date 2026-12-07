"""Line lexing and strict scalar decoding for the AstroViewer protocol."""

MAX_TOKENS = 16
ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_"
WORD_CHARS = ID_CHARS + ".-"


class LexError(Exception):
    """Carries a protocol error code such as SYNTAX, ARG or RANGE."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split one raw input line into whitespace separated tokens."""
    text = line.strip()
    if not text:
        return []
    if len(text) > 512:
        raise LexError("SYNTAX")
    out = []
    for chunk in text.split():
        if len(out) >= MAX_TOKENS:
            raise LexError("SYNTAX")
        out.append(chunk)
    return out


def charset_ok(text, allowed, lo=1, hi=16):
    """Return True when text is a non-empty word drawn from the allowed set."""
    if len(text) < lo or len(text) > hi:
        return False
    for ch in text:
        if ch not in allowed:
            return False
    return True


def decode_id(raw):
    """Decode an object identifier token."""
    if not charset_ok(raw, ID_CHARS, 1, 16):
        raise LexError("SYNTAX")
    return raw


def decode_word(raw):
    """Decode a free-form display word (names may contain dots and dashes)."""
    if not charset_ok(raw, WORD_CHARS, 1, 16):
        raise LexError("SYNTAX")
    return raw


def decode_int(raw, lo, hi):
    """Decode a base-10 integer token inside an inclusive window."""
    body = raw
    neg = False
    if body[:1] == "-":
        neg = True
        body = body[1:]
    if not body or len(body) > 6:
        raise LexError("SYNTAX")
    for ch in body:
        if ch < "0" or ch > "9":
            raise LexError("SYNTAX")
    value = int(body)
    if neg:
        value = -value
    if value < lo or value > hi:
        raise LexError("RANGE")
    return value


def decode_kind(raw):
    """Decode one of the five supported celestial kinds."""
    token = raw.upper()
    if token not in ("STAR", "PLANET", "GALAXY", "NEBULA", "CLUSTER"):
        raise LexError("ARG")
    return token


def parse_pairs(tokens, allowed):
    """Convert key=value tokens into a dict, rejecting unknown or repeated keys."""
    found = {}
    for tok in tokens:
        if "=" not in tok:
            raise LexError("SYNTAX")
        key, _, value = tok.partition("=")
        if not key or not value:
            raise LexError("SYNTAX")
        if key not in allowed:
            raise LexError("SYNTAX")
        if key in found:
            raise LexError("SYNTAX")
        found[key] = value
    return found


def require(found, keys):
    """Raise ARG when a mandatory key is absent from the parsed pair dict."""
    for key in keys:
        if key not in found:
            raise LexError("ARG")
    return found
