"""Line tokenizer, strict scalar decoders and arity table for Extreme Drift."""

ARITY = {
    "INIT": 3,
    "REGISTER": 5,
    "RUN": 6,
    "TUNE": 4,
    "INSPECT": 2,
    "FILTER": 3,
    "LEADERBOARD": 2,
    "STATS": 1,
    "ROLLBACK": 2,
    "EXIT": 1,
    "QUIT": 1,
}

INT64_LIMIT = 10 ** 18
TOKEN_CHARS = 64


class LexError(Exception):
    """Carries one canonical ERR code back to the command router."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a raw protocol line into whitespace-free tokens."""
    return line.split()


def parse_int(token, lo, hi):
    """Decode a base-10 integer and enforce the inclusive bound."""
    body = token[1:] if token.startswith("-") else token
    if not body or any(ch < "0" or ch > "9" for ch in body):
        raise LexError("ARG")
    if len(body) > 19:
        raise LexError("ARG")
    value = int(token)
    if abs(value) > INT64_LIMIT:
        raise LexError("ARG")
    if value < lo or value > hi:
        raise LexError("RANGE")
    return value


def parse_unsigned(token, lo, hi):
    """Reject explicit signs, then delegate to the shared decoder."""
    if token.startswith("-") or token.startswith("+"):
        raise LexError("ARG")
    return parse_int(token, lo, hi)


def valid_id(token):
    """Driver ids are 1..8 chars, uppercase-letter led, no separators."""
    if not token or len(token) > 8:
        return False
    if token[0] < "A" or token[0] > "Z":
        return False
    for ch in token[1:]:
        if not ("A" <= ch <= "Z" or "0" <= ch <= "9" or ch == "_"):
            return False
    return True


def require_id(token):
    """Validate an id token or raise ARG."""
    if not valid_id(token):
        raise LexError("ARG")
    return token


def check_arity(tokens):
    """Return the command name with a guaranteed token count."""
    if len(tokens) > TOKEN_CHARS:
        raise LexError("SYNTAX")
    head = tokens[0]
    want = ARITY.get(head)
    if want is not None and len(tokens) != want:
        raise LexError("SYNTAX")
    return head
