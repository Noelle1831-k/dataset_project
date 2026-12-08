"""Strict line lexer: command names, key=value pairs, and typed decoders."""
import re

class LexError(Exception):
    """Carries a stable protocol error code."""
    def __init__(self, code):
        self.code = code
        super().__init__(code)

ALLOWED = {
    "INIT": {"level"},
    "PLACE": {"id", "kind", "rot", "row", "col"},
    "MOVE": {"id", "row", "col", "rot"},
    "REMOVE": {"id"},
    "UNDO": {"steps"},
    "REPORT": {"kind", "status", "sort", "limit", "hint"},
    "EXIT": set(),
    "QUIT": set(),
}

INT_RE = re.compile(r"-?[0-9]+\Z")

def tokenize(line):
    """Split a non-blank line and reject malformed or duplicate arguments."""
    text = line.strip()
    if not text:
        return None
    parts = text.split()
    command = parts[0].upper()
    if command not in ALLOWED:
        raise LexError("CMD")
    args = {}
    for item in parts[1:]:
        if "=" not in item:
            raise LexError("ARG")
        key, value = item.split("=", 1)
        key = key.lower()
        if not key or value == "" or key in args:
            raise LexError("ARG")
        args[key] = value
    extra = set(args) - ALLOWED[command]
    if extra:
        raise LexError("ARG")
    return command, args

def decode_int(text):
    """Accept only an optional minus followed by decimal digits."""
    if not INT_RE.fullmatch(text):
        raise LexError("TYPE")
    return int(text)

def need_int(args, key, default=None):
    """Read a required integer, or return default when absent."""
    if key not in args:
        if default is None:
            raise LexError("ARG")
        return default
    return decode_int(args[key])

def need_text(args, key, default=None):
    """Read a lower-case token value."""
    if key not in args:
        if default is None:
            raise LexError("ARG")
        return default
    return args[key].lower()

def need_enum(args, key, allowed, default=None):
    """Read an enumerated token value."""
    value = need_text(args, key, default)
    if value not in allowed:
        raise LexError("TYPE")
    return value

def no_args(args):
    """Reject arguments on a command that accepts none."""
    if args:
        raise LexError("ARG")
