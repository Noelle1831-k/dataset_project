"""Line tokenizer and strict integer/argument parsing helpers."""

MAX_ID_LEN = 16
ACTIONS = ("ATTACK", "EVADE", "SCAVENGE", "REST")


class ParseError(Exception):
    """Domain error carrying the exact ERR code printed on stdout."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a raw stdin line into whitespace separated tokens."""
    return line.strip().split()


def parse_int(token):
    """Parse an optionally signed decimal integer, rejecting anything else."""
    if token is None or token == "":
        raise ParseError("ARG")
    body = token[1:] if token[0] in "+-" else token
    if body == "":
        raise ParseError("ARG")
    for ch in body:
        if ch < "0" or ch > "9":
            raise ParseError("ARG")
    value = int(token)
    if value < -2147483647 or value > 2147483647:
        raise ParseError("ARG")
    return value


def parse_zone(token):
    """Parse a zone index and enforce the corridor bounds."""
    zone = parse_int(token)
    if zone < 0 or zone > 23:
        raise ParseError("ZONE")
    return zone


def parse_action(token):
    """Normalize an action keyword and reject unknown ones."""
    action = token.upper()
    if action not in ACTIONS:
        raise ParseError("ACT")
    return action


def require(tokens, count, code="ARG"):
    """Enforce an exact token count for a command."""
    if len(tokens) != count:
        raise ParseError(code)
    return tokens


def parse_id(token):
    """Validate a survivor identifier: non-empty, bounded, no separators."""
    if token is None or len(token) == 0 or len(token) > MAX_ID_LEN:
        raise ParseError("ARG")
    for ch in token:
        low = ch.lower()
        if not ("a" <= low <= "z" or "0" <= ch <= "9" or ch in "_-"):
            raise ParseError("ARG")
    return token


def parse_command(tokens):
    """Return the uppercase verb of a token list."""
    return tokens[0].upper()
