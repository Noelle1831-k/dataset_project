"""Whitespace line tokenizer and strict scalar decoders."""

KEY_MAX = 32
VALUE_MAX = 160
TOKEN_MAX = 160


class CliError(Exception):
    """A recoverable protocol error carrying a stable ERR code."""

    def __init__(self, code: str):
        super().__init__(code)
        self.code = code


def tokenize(line: str):
    """Split a physical line into protocol tokens."""
    return line.strip().split()


def decode_int(text: str, minimum=None, maximum=None) -> int:
    """Decode a base-10 integer without accepting signs or float syntax."""
    if not text or not text.isdigit():
        raise CliError("BAD_ARG")
    value = int(text)
    if minimum is not None and value < minimum:
        raise CliError("BAD_ARG")
    if maximum is not None and value > maximum:
        raise CliError("BAD_ARG")
    return value


def parse_line(line: str):
    """Return (command, fields), rejecting duplicate or malformed pairs."""
    tokens = tokenize(line)
    if not tokens:
        raise CliError("EMPTY")
    command = tokens[0]
    if "=" in command or len(command) > KEY_MAX:
        raise CliError("SYNTAX")
    fields = {}
    for token in tokens[1:]:
        if "=" not in token:
            raise CliError("SYNTAX")
        key, value = token.split("=", 1)
        if not key or len(key) > KEY_MAX or len(value) > VALUE_MAX:
            raise CliError("SYNTAX")
        if key in fields:
            raise CliError("SYNTAX")
        fields[key] = value
    return command, fields


def reject_unknown(fields, allowed):
    """Reject any key outside the command's declared argument set."""
    for key in fields:
        if key not in allowed:
            raise CliError("BAD_ARG")


def require_fields(fields, required):
    """Ensure all mandatory keys are present."""
    for key in required:
        if key not in fields:
            raise CliError("BAD_ARG")


def get_int(fields, key, minimum=None, maximum=None, default=None):
    """Read an optional or required bounded integer field."""
    if key not in fields:
        if default is None:
            raise CliError("BAD_ARG")
        return default
    return decode_int(fields[key], minimum, maximum)
