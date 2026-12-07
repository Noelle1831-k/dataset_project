"""Tokenizing and validation helpers shared by every Speed Shift command."""

LOW_ID_LEN = 1
MAX_ID_LEN = 16
MAX_SEGMENTS = 16


class CliError(Exception):
    """Carries a stable error code that the CLI prints as `ERR <CODE>`."""

    def __init__(self, code):
        Exception.__init__(self, code)
        self.code = code


def split_line(line):
    """Split a raw input line into whitespace separated tokens."""
    tokens = []
    for token in line.split():
        tokens.append(token)
    return tokens


def is_ascii_id(token):
    """IDs are 1..16 ASCII letters, digits or underscore characters."""
    if len(token) < LOW_ID_LEN or len(token) > MAX_ID_LEN:
        return False
    for ch in token:
        if "a" <= ch <= "z" or "A" <= ch <= "Z" or "0" <= ch <= "9" or ch == "_":
            continue
        return False
    return True


def require_id(token, code):
    """Validate an identifier token or raise the caller supplied error code."""
    if not is_ascii_id(token):
        raise CliError(code)
    return token


def parse_int(token, low, high, code):
    """Parse a signed decimal integer inside an inclusive range."""
    body = token
    if body is None or body == "":
        raise CliError(code)
    if body[0] == "+" or body[0] == "-":
        body = body[1:]
    if body == "":
        raise CliError(code)
    for ch in body:
        if ch < "0" or ch > "9":
            raise CliError(code)
    value = int(token, 10)
    if value < low or value > high:
        raise CliError(code)
    return value


def parse_gears(tokens):
    """Parse the trailing gear plan, one gear per segment."""
    if len(tokens) < 1 or len(tokens) > MAX_SEGMENTS:
        raise CliError("BAD_GEAR")
    gears = []
    for token in tokens:
        gears.append(parse_int(token, 1, 6, "BAD_GEAR"))
    return gears


def upto(tokens, index):
    """Return the token at index or None when the command is too short."""
    if index >= len(tokens):
        return None
    return tokens[index]
