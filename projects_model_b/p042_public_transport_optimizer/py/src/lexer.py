"""Line tokenization and strict scalar decoding."""
import re

class CliError(Exception):
    """Carries a stable ERR code through the service layers."""
    def __init__(self, code):
        super().__init__(code)
        self.code = code

_INT_RE = re.compile(r"^-?[0-9]+$")
_ID_RE = re.compile(r"^[A-Za-z0-9]+$")
_MODE_RE = re.compile(r"^[A-Z]+$")

def tokenize(line):
    """Split a protocol line into whitespace-delimited tokens."""
    return line.strip().split()

def decode_fields(tokens, allowed, required):
    """Validate key=value tokens, duplicates, unknown keys, and required keys."""
    data = {}
    for token in tokens:
        if "=" not in token:
            raise CliError("ERR_SYNTAX")
        key, value = token.split("=", 1)
        if key not in allowed or key in data or value == "":
            raise CliError("ERR_ARG")
        data[key] = value
    for key in required:
        if key not in data:
            raise CliError("ERR_ARG")
    return data

def parse_int(text, low, high):
    """Decode an integer and enforce inclusive bounds."""
    if not _INT_RE.match(text):
        raise CliError("ERR_TYPE")
    try:
        value = int(text)
    except ValueError as exc:
        raise CliError("ERR_TYPE") from exc
    if value < low or value > high:
        raise CliError("ERR_RANGE")
    return value

def parse_mode(text):
    """Decode a transport mode token."""
    token = text.upper()
    if not _MODE_RE.match(token):
        raise CliError("ERR_ARG")
    return token

def parse_id(text):
    """Decode an entity identifier."""
    if len(text) < 1 or len(text) > 12 or not _ID_RE.match(text):
        raise CliError("ERR_ARG")
    return text
