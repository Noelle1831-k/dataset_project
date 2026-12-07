"""Tokenizer and strict scalar parsers for the exploration engine."""

MAX_ID_LEN = 8


def tokenize(line):
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def _ascii_digits(text):
    if not text:
        return False
    i = 0
    while i < len(text):
        ch = text[i]
        if ch < "0" or ch > "9":
            return False
        i += 1
    return True


def parse_int(text):
    """Strict base-10 parser: no plus sign, no leading zeros, no whitespace."""
    if not text:
        return None
    negative = False
    body = text
    if text[0] == "-":
        negative = True
        body = text[1:]
        if not body:
            return None
    if not _ascii_digits(body):
        return None
    if len(body) > 1 and body[0] == "0":
        return None
    value = int(body)
    if negative:
        return -value
    return value


def parse_range(text, low, high):
    value = parse_int(text)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def valid_id(text):
    if text is None:
        return False
    n = len(text)
    if n < 1 or n > MAX_ID_LEN:
        return False
    first = text[0]
    if first < "a" or first > "z":
        return False
    i = 1
    while i < n:
        ch = text[i]
        lower = ch >= "a" and ch <= "z"
        digit = ch >= "0" and ch <= "9"
        if not (lower or digit):
            return False
        i += 1
    return True


def parse_command(line):
    tokens = tokenize(line)
    if not tokens:
        return None
    name = tokens[0]
    if name == "QUIT":
        return ("QUIT", [])
    return (name, tokens[1:])
