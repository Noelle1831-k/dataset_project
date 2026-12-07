"""Strict line tokenizer and primitive argument decoders."""


class LexError(Exception):
    """A malformed protocol token or numeric field."""


HEX_DIGITS = set("0123456789ABCDEF")


def tokenize(line):
    """Split one command into an uppercase verb and a key/value map."""
    parts = line.strip().split()
    if not parts:
        return None
    verb = parts[0].upper()
    opts = {}
    for item in parts[1:]:
        if "=" not in item:
            raise LexError("missing equals")
        key, value = item.split("=", 1)
        if not key or not value or not key.isascii() or not key.islower():
            raise LexError("bad key")
        if key in opts:
            raise LexError("duplicate key")
        opts[key] = value
    return verb, opts


def parse_uint(text, low=0, high=1000000000):
    """Decode a base-10 unsigned integer within inclusive bounds."""
    if not text or not text.isdigit():
        raise LexError("not unsigned")
    value = int(text)
    if value < low or value > high:
        raise LexError("out of range")
    return value


def parse_hex(text):
    """Decode a six-digit RGB string into a canonical uppercase token."""
    if len(text) != 6:
        raise LexError("hex length")
    upper = text.upper()
    if any(ch not in HEX_DIGITS for ch in upper):
        raise LexError("hex digit")
    return upper


def parse_enum(text, allowed):
    """Return a canonical enum member or raise a lexical error."""
    if text not in allowed:
        raise LexError("enum")
    return text


def check_keys(opts, required, optional=()):
    """Ensure options are present, known and exactly complete."""
    allowed = set(required) | set(optional)
    if any(key not in allowed for key in opts):
        raise LexError("unknown option")
    if any(key not in opts for key in required):
        raise LexError("missing option")


def parse_word(text, maximum, allow_dash=False):
    """Validate a compact ASCII word used for identifiers and notes."""
    if not text or len(text) > maximum:
        raise LexError("word length")
    for ch in text:
        good = ch.isascii() and (ch.isalnum() or ch in "_-")
        if not good or (ch == "-" and not allow_dash and text != "-"):
            raise LexError("word character")
    return text
