"""Line tokenizer, typed scalar decoders, and syntax validation."""
from dataclasses import dataclass, field

ERR_SYNTAX = "ERR SYNTAX"
ERR_BAD_ARG = "ERR BAD_ARG"
MAX_SIZE = 1_000_000_000_000
MAX_FILES = 1_000_000_000
MAX_ID_LEN = 40
CAPACITY = 256
JOURNAL_CAP = 2048

_ID_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-./")
_KEY_CHARS = set("abcdefghijklmnopqrstuvwxyz_")
_DIGITS = set("0123456789")


@dataclass
class LineScan:
    """A command plus decoded key/value arguments."""
    command: str
    args: dict = field(default_factory=dict)
    error: str = None


def valid_id(text):
    """Return True when text is a structurally valid folder identifier."""
    if not text or len(text) > MAX_ID_LEN:
        return False
    return all(ch in _ID_CHARS for ch in text)


def decode_int(text, maximum):
    """Decode an unsigned decimal scalar bounded by maximum, else None."""
    if not text or any(ch not in _DIGITS for ch in text):
        return None
    value = int(text)
    if value < 0 or value > maximum:
        return None
    return value


def scan_line(line):
    """Split one raw line into command and token map; blanks give empty command."""
    parts = line.split()
    if not parts:
        return LineScan("")
    command = parts[0]
    args = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            return LineScan(command, args, ERR_SYNTAX)
        key, value = token.split("=")
        if not key or any(ch not in _KEY_CHARS for ch in key) or key in args:
            return LineScan(command, args, ERR_SYNTAX)
        args[key] = value
    return LineScan(command, args, None)


def require_keys(args, required, optional=()):
    """Validate exact argument surface; returns an error string or None."""
    allowed = set(required) | set(optional)
    for key in args:
        if key not in allowed:
            return ERR_SYNTAX
    for key in required:
        if key not in args:
            return ERR_SYNTAX
    return None
