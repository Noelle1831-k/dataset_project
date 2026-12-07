"""Line tokenizer and primitive decoders for the NoteCloud protocol."""
import re

MAX_PARAMS = 8
INT_LIMIT = 2147483647
_WORD = re.compile(r"^[A-Za-z]+$")


class ProtocolError(Exception):
    """Carries an ERR code back to the CLI loop."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_command(line):
    """Return the leading command word, uppercased and validated."""
    parts = line.split()
    if not parts:
        raise ProtocolError("SYNTAX")
    word = parts[0]
    if _WORD.match(word) is None:
        raise ProtocolError("SYNTAX")
    return word.upper(), parts[1:]


def tokenize(line):
    """Decode `key=value` tokens into an ordered parameter dict."""
    cmd, tokens = split_command(line)
    if len(tokens) > MAX_PARAMS:
        raise ProtocolError("ARGS")
    params = {}
    for token in tokens:
        if token.count("=") != 1:
            raise ProtocolError("SYNTAX")
        key, value = token.split("=")
        if not key or not value:
            raise ProtocolError("SYNTAX")
        key = key.lower()
        if key in params:
            raise ProtocolError("ARGS")
        params[key] = value
    return cmd, params


def reject_unknown(params, allowed):
    """Ensure no parameter outside the command whitelist was supplied."""
    for key in params:
        if key not in allowed:
            raise ProtocolError("ARGS")


def require(params, key, allowed):
    """Fetch a mandatory parameter; absence is an ARGS error."""
    reject_unknown(params, allowed)
    value = params.get(key)
    if value is None:
        raise ProtocolError("ARGS")
    return value


def optional(params, key, allowed, default=None):
    """Fetch an optional parameter with a caller supplied fallback."""
    reject_unknown(params, allowed)
    return params.get(key, default)


def int_token(text):
    """True when the token is a strictly plain decimal integer."""
    body = text[1:] if text.startswith("-") else text
    if not body:
        return False
    for ch in body:
        if ch not in "0123456789":
            return False
    return True


def decode_int(text):
    """Convert a validated integer token into a Python int."""
    if not int_token(text):
        raise ProtocolError("VALUE")
    return int(text)


def int_param(params, key, allowed, default=None, required=False):
    """Decode an integer parameter and enforce the optional presence flag."""
    reject_unknown(params, allowed)
    if key not in params:
        if required:
            raise ProtocolError("ARGS")
        return default
    return decode_int(params[key])


def bounded(number, low, high):
    """Reject integers outside the inclusive protocol range."""
    if number < low or number > high or number > INT_LIMIT:
        raise ProtocolError("VALUE")
    return number
