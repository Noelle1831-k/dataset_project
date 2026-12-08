"""Strict line tokenizer and bounded scalar decoders for the battle CLI."""

MAX_TOKEN_LEN = 24


class LexError(Exception):
    """Raised with a stable ERR code when a command cannot be decoded."""

    def __init__(self, code, detail=""):
        Exception.__init__(self, code)
        self.code = code
        self.detail = detail


def split_line(line):
    """Split one raw stdin line into whitespace separated tokens."""
    body = line.strip()
    if not body:
        return []
    return body.split()


def is_integer_token(text):
    """True when text is a canonical signed decimal integer."""
    if not text:
        return False
    digits = text[1:] if text[0] == "-" else text
    if not digits:
        return False
    if len(digits) > 1 and digits[0] == "0":
        return False
    for char in digits:
        if char < "0" or char > "9":
            return False
    return True


def decode_int(text, low, high):
    """Decode an integer inside [low, high] or raise TYPE/RANGE."""
    if not is_integer_token(text):
        raise LexError("TYPE")
    value = int(text)
    if value < low or value > high:
        raise LexError("RANGE")
    return value


def decode_enum(text, allowed):
    """Decode a member of a fixed upper-case enumeration or raise ARG."""
    if text not in allowed:
        raise LexError("ARG")
    return text


def parse_pairs(tokens, allowed):
    """Parse key=value tokens into a dict, rejecting bad/unknown/duplicate keys."""
    if len(tokens) > len(allowed):
        raise LexError("SYNTAX")
    result = {}
    for token in tokens:
        if len(token) > MAX_TOKEN_LEN or "=" not in token:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        if not key or not value or key not in allowed:
            raise LexError("SYNTAX")
        if key in result:
            raise LexError("SYNTAX")
        result[key] = value
    return result
