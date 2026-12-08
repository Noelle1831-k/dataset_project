"""Line tokenizer, identifier checks and typed integer decoding."""

MAX_TOKENS = 8


class LexError(ValueError):
    """Typed rejection raised by any decoder in this module."""

    def __init__(self, code, field, value):
        super().__init__(code)
        self.code = code
        self.field = field
        self.value = value


def tokenize(line):
    """Split one protocol line on arbitrary whitespace."""
    return line.strip().split()


def expect_arity(tokens, low, high, field="argc"):
    """Enforce an inclusive token-count window."""
    count = len(tokens)
    if count < low or count > high:
        raise LexError("ARG", field, str(count))
    return count


def is_ident(text, max_len):
    """Identifiers are non-empty alnum/_/- strings of bounded length."""
    if not text or len(text) > max_len:
        return False
    for ch in text:
        if not ("a" <= ch <= "z" or "A" <= ch <= "Z" or "0" <= ch <= "9"
                or ch == "_" or ch == "-"):
            return False
    return True


def parse_int(text, low, high, field):
    """Strict signed decimal decoder with an explicit inclusive range."""
    sign = 1
    body = text
    if body[:1] in ("+", "-"):
        if body[:1] == "-":
            sign = -1
        body = body[1:]
    if not body:
        raise LexError("ARG", field, text)
    for ch in body:
        if not ("0" <= ch <= "9"):
            raise LexError("ARG", field, text)
    value = sign * int(body, 10)
    if value < low or value > high:
        raise LexError("RANGE", field, text)
    return value


def decode_id(text, low, high):
    """Player identifiers are positive integers."""
    return parse_int(text, low, high, "id")


def decode_delta(text, low, high):
    """Score deltas may be negative but stay inside a fixed window."""
    return parse_int(text, low, high, "delta")


def decode_limit(text, low, high, field):
    """Decoder shared by rollback counts and leaderboard depths."""
    return parse_int(text, low, high, field)


def decode_name(text):
    """Validate and return a player display name."""
    if not is_ident(text, 16):
        raise LexError("ARG", "name", text)
    return text


def decode_game(text):
    """Validate and return a game key."""
    if not is_ident(text, 12):
        raise LexError("ARG", "game", text)
    return text
