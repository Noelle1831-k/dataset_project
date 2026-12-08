"""Line tokenizer and typed decoders for the formatter protocol."""
import re

INT_LIMIT = 10 ** 9
ID_RE = re.compile(r"^[A-Za-z0-9_-]{1,32}$")
COL_RE = re.compile(r"^[A-Za-z][A-Za-z0-9_]{0,15}$")
CMD_RE = re.compile(r"^[A-Za-z]+$")
INT_RE = re.compile(r"^-?\d+$")


class CliError(Exception):
    """Carries a stable protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def require_keys(params, required, optional=()):
    """Validate the exact key set for one command."""
    allowed = set(required) | set(optional)
    if any(key not in allowed for key in params):
        raise CliError("SYNTAX")
    if any(key not in params for key in required):
        raise CliError("SYNTAX")


def decode_int(text):
    """Decode a canonical decimal integer within the fixed cell range."""
    if text is None or not INT_RE.fullmatch(text):
        raise CliError("ARG")
    value = int(text)
    if value < -INT_LIMIT or value > INT_LIMIT:
        raise CliError("ARG")
    return value


def decode_list(text, limit=8):
    """Decode a comma-separated non-empty token list."""
    if text is None:
        raise CliError("ARG")
    parts = text.split(",")
    if len(parts) == 0 or len(parts) > limit or any(not part for part in parts):
        raise CliError("ARG")
    return parts


def decode_row(text, width):
    """Decode a full row and enforce the schema width."""
    parts = decode_list(text, 8)
    if width <= 0 or len(parts) != width:
        raise CliError("ARG")
    return [decode_int(part) for part in parts]


def tokenize(line):
    """Split a line into an uppercase command and key/value parameters."""
    words = line.split()
    if not words:
        return None
    command = words[0]
    if not CMD_RE.fullmatch(command):
        raise CliError("SYNTAX")
    params = {}
    for item in words[1:]:
        if item.count("=") != 1:
            raise CliError("SYNTAX")
        key, value = item.split("=", 1)
        if not key or not value or key in params:
            raise CliError("SYNTAX")
        params[key] = value
    return command.upper(), params
