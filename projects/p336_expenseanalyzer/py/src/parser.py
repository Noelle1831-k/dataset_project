MAX_AMOUNT = 1000000000
KINDS = ("exp", "inc")


class ParseError(Exception):
    """Raised when a command line cannot be tokenized or validated."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def parse_int(token):
    """Parse a base-10 integer token, rejecting signs and junk characters."""
    if not token:
        raise ParseError("SYNTAX")
    body = token
    if body[0] == "-":
        body = body[1:]
    elif body[0] == "+":
        body = body[1:]
    if not body:
        raise ParseError("SYNTAX")
    for ch in body:
        if ch < "0" or ch > "9":
            raise ParseError("SYNTAX")
    value = int(token)
    return value


def parse_positive(token):
    """Parse a strictly positive bounded integer."""
    value = parse_int(token)
    if value <= 0:
        raise ParseError("ARG")
    if value > MAX_AMOUNT:
        raise ParseError("ARG")
    return value


def parse_word(token):
    """Validate a category or note token: lowercase letters and digits."""
    if not token:
        raise ParseError("SYNTAX")
    if len(token) > 40:
        raise ParseError("SYNTAX")
    for ch in token:
        if ch < "a" or ch > "z":
            if ch < "0" or ch > "9":
                raise ParseError("SYNTAX")
    return token


def split_line(raw):
    """Split a raw stdin line into tokens, ignoring trailing carriage returns."""
    text = raw.rstrip("\r\n")
    tokens = []
    current = []
    for ch in text:
        if ch == " " or ch == "\t":
            if current:
                tokens.append("".join(current))
                current = []
            continue
        current.append(ch)
    if current:
        tokens.append("".join(current))
    return tokens


def check_arity(tokens, low, high):
    """Ensure the token count sits inside an inclusive range."""
    if len(tokens) - 1 < low or len(tokens) - 1 > high:
        raise ParseError("SYNTAX")
    return True
