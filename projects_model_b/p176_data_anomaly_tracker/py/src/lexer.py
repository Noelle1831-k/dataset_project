"""Line tokenizer and typed decoders for the tracker protocol."""

INT_MIN = -1_000_000_000
INT_MAX = 1_000_000_000
NAME_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"


class ParseError(Exception):
    """A recoverable syntax or argument failure."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a non-blank protocol line into whitespace-delimited tokens."""
    return line.strip().split()


def parse_int(token, low=INT_MIN, high=INT_MAX):
    """Decode a base-10 integer with an explicit range check."""
    try:
        if token.startswith("+") or token.startswith("-"):
            body = token[1:]
        else:
            body = token
        if not body or not body.isdigit():
            raise ParseError("BAD_ARG")
        value = int(token, 10)
    except (TypeError, ValueError):
        raise ParseError("BAD_ARG")
    if value < low or value > high:
        raise ParseError("BAD_ARG")
    return value


def valid_name(token):
    """Accept compact ASCII identifiers starting with a letter."""
    if not token or len(token) > 24 or token[0].isdigit():
        return False
    return all(ch in NAME_CHARS for ch in token)


def collect_params(tokens):
    """Decode `key=value` tokens, rejecting malformed or duplicate keys."""
    params = {}
    for token in tokens:
        if token.count("=") != 1:
            raise ParseError("SYNTAX")
        key, value = token.split("=", 1)
        if not key or not value or key in params:
            raise ParseError("BAD_ARG")
        params[key] = value
    return params


def parse_command(line):
    """Return a canonical command word and the remaining raw tokens."""
    tokens = tokenize(line)
    if not tokens:
        raise ParseError("SYNTAX")
    return tokens[0].upper(), tokens[1:]
