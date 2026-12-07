"""Line protocol tokenizer and typed field decoders."""
import re

WORD_RE = re.compile(r"[A-Za-z0-9_.-]+")


class CliError(Exception):
    """A recoverable protocol error carrying one canonical code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def decode_int(text, low, high):
    """Decode a signed decimal integer and enforce inclusive bounds."""
    if text is None or text == "":
        raise CliError("ARG")
    if not re.fullmatch(r"-?[0-9]+", text):
        raise CliError("ARG")
    try:
        value = int(text)
    except ValueError:
        raise CliError("ARG")
    if value < low or value > high:
        raise CliError("ARG")
    return value


def decode_word(text, label="word"):
    """Decode a short alphanumeric token used by ids, styles, and labels."""
    if text is None or not WORD_RE.fullmatch(text) or len(text) > 24:
        raise CliError("ARG")
    if label == "id" and len(text) > 16:
        raise CliError("ARG")
    return text


def parse_line(line):
    """Split a command line into an uppercase verb and unique key/value fields."""
    stripped = line.strip()
    if not stripped:
        return None
    parts = stripped.split()
    command = parts[0].upper()
    if not re.fullmatch(r"[A-Z]+", command):
        raise CliError("SYNTAX")
    fields = {}
    for part in parts[1:]:
        if part.count("=") != 1:
            raise CliError("SYNTAX")
        key, value = part.split("=", 1)
        if not key or value == "":
            raise CliError("SYNTAX")
        key = key.lower()
        if key in fields:
            raise CliError("SYNTAX")
        fields[key] = value
    return command, fields


def require_fields(fields, allowed, required=()):
    """Reject unknown keys and missing mandatory keys for one command."""
    for key in fields:
        if key not in allowed:
            raise CliError("ARG")
    for key in required:
        if key not in fields:
            raise CliError("ARG")
    return fields
