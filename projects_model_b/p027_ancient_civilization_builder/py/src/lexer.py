"""Tokenization and typed field decoding for the civilization command stream."""

MAX_INT = 1_000_000_000
MAX_ID_LEN = 16
ID_CHARS = set("abcdefghijklmnopqrstuvwxyz0123456789_")


class LexError(Exception):
    """Raised when a line cannot be decoded into a well typed command."""

    def __init__(self, code, detail=""):
        super().__init__(code)
        self.code = code
        self.detail = detail


def tokenize(line):
    """Split a raw line on spaces and drop empty fragments."""
    return [t for t in line.strip().split(" ") if t]


def parse_int(text, lo=0, hi=MAX_INT):
    """Decode a base-10 non-negative integer within inclusive bounds."""
    if not text or len(text) > 12:
        raise LexError("TYPE", text)
    for ch in text:
        if ch < "0" or ch > "9":
            raise LexError("TYPE", text)
    value = int(text)
    if value < lo or value > hi:
        raise LexError("RANGE", text)
    return value


def parse_ident(text):
    """Validate a structure id: 1..16 lowercase alnum/underscore, letter first."""
    if not text or len(text) > MAX_ID_LEN or text[0] < "a" or text[0] > "z":
        raise LexError("ARG", text)
    for ch in text:
        if ch not in ID_CHARS:
            raise LexError("ARG", text)
    return text


def split_fields(tokens):
    """Decode k=v tokens into a dict, rejecting duplicates and bare tokens."""
    fields = {}
    for tok in tokens:
        if "=" not in tok:
            raise LexError("SYNTAX", tok)
        key, _, val = tok.partition("=")
        if not key or not val or key in fields:
            raise LexError("SYNTAX", tok)
        fields[key] = val
    return fields


def parse_line(line, allowed, required=()):
    """Return (verb, fields) for one command line or raise LexError."""
    tokens = tokenize(line)
    if not tokens:
        raise LexError("SYNTAX", "empty")
    verb = tokens[0]
    if "=" in verb or len(verb) > 8:
        raise LexError("SYNTAX", verb)
    for ch in verb:
        if ch < "a" or ch > "z":
            if ch < "A" or ch > "Z":
                raise LexError("SYNTAX", verb)
    fields = split_fields(tokens[1:])
    for key in fields:
        if key not in allowed:
            raise LexError("SYNTAX", key)
    for key in required:
        if key not in fields:
            raise LexError("ARG", key)
    return verb.upper(), fields


def parse_choice(value, choices, code="ARG"):
    """Validate a string field against a closed vocabulary."""
    if value not in choices:
        raise LexError(code, value)
    return value
