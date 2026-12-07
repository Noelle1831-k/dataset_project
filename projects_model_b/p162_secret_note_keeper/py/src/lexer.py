"""Line tokenizer and strict numeric decoders for the note protocol."""

COMMANDS = ("ADD", "EDIT", "DELETE", "UNDO", "FIND", "SHOW", "REPORT")
ARITY = {"ADD": 5, "EDIT": 4, "DELETE": 1, "UNDO": 1,
         "FIND": 4, "SHOW": 1, "REPORT": 2}
MAX_TOKEN = 80
MAX_TOKENS = 12


class LexError(Exception):
    """A malformed line or numeric argument."""


def tokenize(line):
    """Split one protocol line, rejecting overlong or oversized token sets."""
    text = line.strip()
    if not text:
        return []
    parts = text.split()
    if len(parts) > MAX_TOKENS:
        raise LexError("too many tokens")
    for token in parts:
        if len(token) > MAX_TOKEN:
            raise LexError("token too long")
    return parts


def decode_int(token):
    """Decode an optionally signed decimal integer with no trailing junk."""
    if not token:
        raise LexError("empty number")
    pos = 0
    sign = 1
    if token[0] in "+-":
        sign = -1 if token[0] == "-" else 1
        pos = 1
    if pos >= len(token):
        raise LexError("missing digits")
    value = 0
    while pos < len(token):
        ch = token[pos]
        if ch < "0" or ch > "9":
            raise LexError("bad digit")
        value = value * 10 + ord(ch) - 48
        if value > 2147483647:
            raise LexError("number overflow")
        pos += 1
    return sign * value


def parse_command(line):
    """Return (uppercase command, args) after arity validation."""
    parts = tokenize(line)
    if not parts:
        return None, []
    command = parts[0]
    args = parts[1:]
    if command not in ARITY:
        raise LexError("unknown command")
    if len(args) != ARITY[command]:
        raise LexError("wrong arity")
    return command, args


def token_ok(token, limit):
    """Validate a bounded, printable protocol token."""
    if not token or len(token) > limit:
        return False
    return all(32 <= ord(ch) <= 126 for ch in token)
