"""Line tokenizer plus strict scalar decoders shared by the CLI handlers."""

MAX_INT_DIGITS = 9
SIGN_CHARS = ("-",)


class TokenError(Exception):
    """Carries one ERR code back to the command loop."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_tokens(line):
    """Whitespace split that silently drops padding."""
    return line.split()


def is_word(text):
    """Letters and underscores only: verb/key shape gate."""
    if not text:
        return False
    for ch in text:
        if not (("a" <= ch <= "z") or ("A" <= ch <= "Z") or ch == "_"):
            return False
    return True


def parse_verb(tokens):
    """Upper-case the leading token or report a syntax fault."""
    if not tokens:
        raise TokenError("SYNTAX")
    verb = tokens[0]
    if not is_word(verb):
        raise TokenError("SYNTAX")
    return verb.upper()


def parse_pairs(tokens):
    """Build the `key=value` mapping, rejecting duplicates and stray tokens."""
    fields = {}
    for token in tokens:
        if token.count("=") != 1:
            raise TokenError("SYNTAX")
        key, value = token.split("=")
        if not is_word(key) or not value:
            raise TokenError("SYNTAX")
        if key in fields:
            raise TokenError("SYNTAX")
        fields[key] = value
    return fields


def decode_int(text, low, high):
    """Strict base-10 decode inside an inclusive range; None on any fault."""
    if not text:
        return None
    signed = text[0] in SIGN_CHARS
    body = text[1:] if signed else text
    if not body or len(body) > MAX_INT_DIGITS:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = int(text)
    if value < low or value > high:
        return None
    return value


def check_keys(fields, allowed, required):
    """Reject unknown keys and missing mandatory keys."""
    for key in fields:
        if key not in allowed:
            return False
    for key in required:
        if key not in fields:
            return False
    return True
