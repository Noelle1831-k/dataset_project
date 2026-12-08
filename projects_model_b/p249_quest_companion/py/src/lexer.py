"""Line tokenization and canonical field validation for the quest shell."""

MAX_ID = 24
MAX_NAME = 32
MAX_TAGS = 4
MAX_TAG = 12


class LexError(Exception):
    """Carries a stable protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def ascii_alnum(ch):
    """Return True for one ASCII letter or digit."""
    return ("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9")


def valid_token(text, limit, allow_dot=False):
    """Validate a compact identifier or display name."""
    if not text or len(text) > limit:
        return False
    for ch in text:
        if ascii_alnum(ch) or ch in "_-":
            continue
        if allow_dot and ch == ".":
            continue
        return False
    return True


def decode_nonnegative(raw):
    """Decode plain ASCII decimal digits into an int."""
    if not raw or len(raw) > 9:
        raise LexError("TYPE")
    for ch in raw:
        if ch < "0" or ch > "9":
            raise LexError("TYPE")
    return int(raw)


def split_tags(raw):
    """Split and validate a comma-separated tag list."""
    parts = raw.split(",")
    if len(parts) > MAX_TAGS:
        raise LexError("TAG")
    seen = []
    for part in parts:
        if not valid_token(part, MAX_TAG) or not part.isascii():
            raise LexError("TAG")
        tag = part.lower()
        if tag in seen:
            raise LexError("TAG")
        seen.append(tag)
    return tuple(seen)


def lex_line(line):
    """Return (command, fields) or None for a blank line."""
    stripped = line.strip()
    if not stripped:
        return None
    tokens = stripped.split()
    command = tokens[0].upper()
    if not command.isalpha() or not command.isascii() or len(command) > 16:
        raise LexError("CMD")
    fields = {}
    for token in tokens[1:]:
        if token.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        key = key.lower()
        if not key or not value or not key.isascii() or len(key) > 24:
            raise LexError("SYNTAX")
        if key[0] < "a" or key[0] > "z":
            raise LexError("SYNTAX")
        for ch in key:
            if not ("a" <= ch <= "z" or "0" <= ch <= "9" or ch == "_"):
                raise LexError("SYNTAX")
        if key in fields:
            raise LexError("ARG")
        fields[key] = value
    return command, fields
