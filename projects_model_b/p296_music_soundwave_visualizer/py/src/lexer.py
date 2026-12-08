"""Token, integer, key/value, and predicate decoding for the CLI."""

MAX_TOKENS = 32
MAX_TOKEN_LEN = 64
OPS = ("==", "!=", "<=", ">=", "<", ">", "=")


class DecodeError(Exception):
    """A recoverable lexical or numeric error."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_line(line):
    """Split one raw input line into bounded tokens."""
    text = line.strip()
    if not text:
        return []
    tokens = text.split()
    if len(tokens) > MAX_TOKENS:
        raise DecodeError("SYNTAX")
    for token in tokens:
        if len(token) > MAX_TOKEN_LEN:
            raise DecodeError("SYNTAX")
    return tokens


def parse_int(text, low, high):
    """Decode a decimal integer and enforce an inclusive range."""
    if text is None or text == "":
        raise DecodeError("SYNTAX")
    body = text[1:] if text[0] in "+-" else text
    if body == "" or not body.isdigit():
        raise DecodeError("SYNTAX")
    if len(body) > 18:
        raise DecodeError("RANGE")
    value = int(text, 10)
    if value < low or value > high:
        raise DecodeError("RANGE")
    return value


def parse_kv(token):
    """Decode one strict key=value assignment."""
    if token.count("=") != 1:
        raise DecodeError("SYNTAX")
    key, value = token.split("=", 1)
    if not key or not value:
        raise DecodeError("SYNTAX")
    key = key.lower()
    if not key.replace("_", "").isalnum():
        raise DecodeError("SYNTAX")
    return key, value


def parse_assignments(tokens):
    """Decode a token list into a duplicate-free assignment map."""
    values = {}
    for token in tokens:
        key, value = parse_kv(token)
        if key in values:
            raise DecodeError("ARG")
        values[key] = value
    return values


def parse_predicate(token):
    """Decode the attached field<op>value predicate token."""
    cut = None
    found = None
    for op in OPS:
        pos = token.find(op)
        if pos > 0 and (cut is None or pos < cut):
            cut = pos
            found = op
    if found is None:
        raise DecodeError("SYNTAX")
    field = token[:cut].lower()
    value = token[cut + len(found):]
    if not field or not value:
        raise DecodeError("SYNTAX")
    return field, "==" if found == "=" else found, value


def valid_id(track_id):
    """Check the portable 1..16 character track identifier grammar."""
    if not 1 <= len(track_id) <= 16:
        return False
    for char in track_id:
        if not (char.isalnum() or char in "_-"):
            return False
    return True


def command_name(token):
    """Normalize a command token without hiding malformed input."""
    return token.upper() if token else ""
