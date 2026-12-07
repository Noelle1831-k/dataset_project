"""Strict tokenizer and integer parsers for the war command protocol."""

MAX_TOKEN = 15
MAX_INT = 1000000000
TYPE_CODES = ("INF", "ARC", "CAV")


def tokenize(line):
    """Split one protocol line into whitespace separated tokens."""
    tokens = []
    current = ""
    for ch in line:
        if ch == " " or ch == "\t" or ch == "\r" or ch == "\n":
            if current != "":
                tokens.append(current)
                current = ""
        else:
            current += ch
    if current != "":
        tokens.append(current)
    return tokens


def parse_int(token):
    """Parse an optional signed decimal integer, returning None on any defect."""
    if token is None or token == "":
        return None
    sign = 1
    body = token
    if body[0] == "+" or body[0] == "-":
        if body[0] == "-":
            sign = -1
        body = body[1:]
    if body == "" or len(body) > 10:
        return None
    total = 0
    for ch in body:
        if ch < "0" or ch > "9":
            return None
        total = total * 10 + (ord(ch) - 48)
    value = sign * total
    if value > MAX_INT or value < -MAX_INT:
        return None
    return value


def parse_nonneg(token):
    """Parse an integer that must be zero or positive."""
    value = parse_int(token)
    if value is None:
        return None
    if value < 0:
        return None
    return value


def _ascii_alnum(ch):
    if "A" <= ch <= "Z":
        return True
    if "a" <= ch <= "z":
        return True
    if "0" <= ch <= "9":
        return True
    return False


def valid_id(token):
    """Validate a unit identifier: 1..15 ASCII alphanumeric/underscore/dash."""
    if token is None or token == "":
        return False
    if len(token) > MAX_TOKEN:
        return False
    for ch in token:
        if not _ascii_alnum(ch) and ch != "_" and ch != "-":
            return False
    return True


def known_type(token):
    """Return the canonical type code, or None when the token is unknown."""
    for code in TYPE_CODES:
        if code == token:
            return code
    return None


def is_blank(line):
    """True when a raw input line carries no tokens at all."""
    return len(tokenize(line)) == 0


def error(code):
    """Render the canonical error line for a diagnostic code."""
    return "ERR " + code
