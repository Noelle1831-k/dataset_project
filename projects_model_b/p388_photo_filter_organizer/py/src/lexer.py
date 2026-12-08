"""Line tokenizer and typed field decoders for the filter organizer CLI."""

STYLES = ("WARM", "COOL", "MONO", "VINTAGE", "NEON")
STYLE_SET = frozenset(STYLES)
MAX_ID = 64
MAX_TEXT = 96
MAX_TAGS = 8


class LexError(Exception):
    """Raised when a raw line cannot be decoded into a canonical token map."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_words(line):
    """Split a raw line into whitespace-separated words, rejecting empties."""
    words = []
    for chunk in line.split():
        if chunk:
            words.append(chunk)
    return words


def parse_line(line):
    """Return (verb, fields) where fields is a dict of raw string values."""
    words = split_words(line)
    if not words:
        raise LexError("BAD_SYNTAX")
    verb = words[0].upper()
    if not verb.isalpha():
        raise LexError("BAD_SYNTAX")
    fields = {}
    for word in words[1:]:
        if "=" not in word:
            raise LexError("BAD_SYNTAX")
        key, _, value = word.partition("=")
        if not key or not value:
            raise LexError("BAD_SYNTAX")
        key = key.lower()
        if key in fields:
            raise LexError("BAD_SYNTAX")
        fields[key] = value
    return verb, fields


def decode_int(raw, lo, hi):
    """Decode a base-10 integer in [lo, hi] with explicit sign handling."""
    if not raw:
        raise LexError("BAD_SYNTAX")
    body = raw[1:] if raw[0] in "+-" else raw
    if not body or not body.isdigit():
        raise LexError("BAD_SYNTAX")
    value = int(raw)
    if value < lo or value > hi:
        raise LexError("BAD_RANGE")
    return value


def decode_text(raw, allow_dash=False):
    """Decode a printable token of bounded length, optionally mapping '-' to empty."""
    if len(raw) > MAX_TEXT:
        raise LexError("BAD_SYNTAX")
    for ch in raw:
        if ch.isspace() or ord(ch) < 33 or ord(ch) > 126:
            raise LexError("BAD_SYNTAX")
    if allow_dash and raw == "-":
        return ""
    if raw == "-":
        raise LexError("EMPTY_FIELD")
    return raw


def decode_style(raw):
    """Decode a style token, returning the canonical uppercase enum name."""
    token = raw.upper()
    if token not in STYLE_SET:
        raise LexError("BAD_STYLE")
    return token


def decode_tags(raw):
    """Decode a comma separated tag list into lowercase unique tokens."""
    if raw == "-":
        return []
    parts = raw.split(",")
    if len(parts) > MAX_TAGS:
        raise LexError("BAD_TAGS")
    tags = []
    for part in parts:
        if not part:
            raise LexError("BAD_TAGS")
        tag = part.lower()
        if not tag.isalnum() or len(tag) > 24:
            raise LexError("BAD_TAGS")
        if tag not in tags:
            tags.append(tag)
    return tags
