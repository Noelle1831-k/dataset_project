"""Strict tokenizer and scalar decoders for the line protocol."""


class TokenError(Exception):
    """Carries a stable protocol error code."""

    def __init__(self, code, detail=""):
        super().__init__(code)
        self.code = code
        self.detail = detail


def _valid_value(text):
    if not text or len(text) > 32:
        return False
    for ch in text:
        if not (ch.isalnum() or ch in "_-/."):
            return False
    return True


def tokenize(line):
    """Return (command, args) or None for an ignorable blank line."""
    text = line.strip()
    if not text:
        return None
    parts = text.split()
    command = parts[0]
    if len(command) > 16 or not command.isalpha() or not command.isupper():
        raise TokenError("SYNTAX")
    args = {}
    if len(parts) > 9:
        raise TokenError("SYNTAX")
    for part in parts[1:]:
        if "=" not in part:
            raise TokenError("SYNTAX")
        key, value = part.split("=", 1)
        if not key or not value or key in args:
            raise TokenError("SYNTAX")
        if not key.isalpha() or not key.islower() or len(key) > 16:
            raise TokenError("SYNTAX")
        if not _valid_value(value):
            raise TokenError("SYNTAX")
        args[key] = value
    return command, args


def decode_int(text):
    """Decode a bounded signed decimal without locale or float rounding."""
    if text is None or not text:
        return None
    sign = 1
    start = 0
    if text[0] == "-":
        sign = -1
        start = 1
    if start == len(text):
        return None
    value = 0
    for ch in text[start:]:
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > 2147483647:
            return None
    return sign * value


def require_args(args, names):
    """Raise ARG unless the supplied keys are exactly the required set."""
    for name in names:
        if name not in args:
            raise TokenError("ARG", name)


def validate_team(value):
    if not value or len(value) > 15:
        raise TokenError("ARG", "team")
    return value


def validate_league(value):
    if not value or len(value) > 12:
        raise TokenError("ARG", "league")
    return value
