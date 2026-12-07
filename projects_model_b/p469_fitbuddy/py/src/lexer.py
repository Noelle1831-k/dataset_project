"""Line tokenization and strict scalar decoding for the FitBuddy engine."""


class InputError(Exception):
    """Protocol failure carrying a stable error code."""

    def __init__(self, code, detail=""):
        super().__init__(detail or code)
        self.code = code
        self.detail = detail


def require_argc(tokens, expected, usage):
    """Reject commands whose token count differs from the declared shape."""
    if len(tokens) != expected:
        raise InputError("SYNTAX", usage)


def tokenize(line):
    """Split one input line into whitespace-delimited tokens."""
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def decode_int(token, label, low=None, high=None):
    """Decode a base-10 integer and enforce inclusive numeric bounds."""
    if token is None or token == "":
        raise InputError("SYNTAX", label)
    sign = 1
    digits = token
    if token[0] in ("+", "-"):
        sign = -1 if token[0] == "-" else 1
        digits = token[1:]
    if not digits:
        raise InputError("SYNTAX", label)
    for char in digits:
        if char < "0" or char > "9":
            raise InputError("SYNTAX", label)
    value = sign * int(digits)
    if low is not None and value < low:
        raise InputError("DOMAIN", label)
    if high is not None and value > high:
        raise InputError("DOMAIN", label)
    return value


def decode_uid(token):
    """Validate a compact ASCII user identifier."""
    if token is None or not 1 <= len(token) <= 12:
        raise InputError("SYNTAX", "uid")
    for char in token:
        if not (char.isascii() and (char.isalnum() or char in "_-")):
            raise InputError("SYNTAX", "uid")
    return token


def decode_choice(token, allowed, label):
    """Normalize one enumerated token to upper case or fail as syntax."""
    if token is None:
        raise InputError("SYNTAX", label)
    normalized = token.upper()
    if normalized not in allowed:
        raise InputError("DOMAIN", label)
    return normalized
