"""Line tokenizer plus strict integer and identifier validation helpers."""

MAX_ID_LEN = 32
MAX_NAME_LEN = 96
MAX_ABS_INT = 1000000


def tokenize(line):
    """Split a trimmed line into whitespace separated tokens."""
    return line.split()


def head_and_rest(line):
    """Return (command, remainder) where remainder is raw text after the command."""
    text = line.strip()
    if not text:
        return ("", "")
    idx = 0
    n = len(text)
    while idx < n and not text[idx].isspace():
        idx += 1
    cmd = text[:idx]
    rest = text[idx:].strip()
    return (cmd, rest)


def split_fields(rest, count):
    """Split rest into at most count leading tokens plus the trailing remainder."""
    fields = []
    pos = 0
    n = len(rest)
    while len(fields) < count and pos < n:
        while pos < n and rest[pos].isspace():
            pos += 1
        start = pos
        while pos < n and not rest[pos].isspace():
            pos += 1
        if start == pos:
            break
        fields.append(rest[start:pos])
    tail = rest[pos:].strip()
    return (fields, tail)


def parse_int(tok):
    """Parse a strict base-10 integer, returning None when malformed or oversized."""
    if not tok:
        return None
    body = tok
    neg = False
    if body[0] == "-":
        neg = True
        body = body[1:]
    elif body[0] == "+":
        return None
    if not body:
        return None
    digits = 0
    for ch in body:
        if ch < "0" or ch > "9":
            return None
        digits += 1
    if digits > 14:
        return None
    value = int(body)
    if value > MAX_ABS_INT:
        return None
    return -value if neg else value


def parse_non_negative(tok):
    """Parse a non-negative integer, rejecting signs and malformed tokens."""
    val = parse_int(tok)
    if val is None or val < 0:
        return None
    return val


def valid_id(tok):
    """Validate an entity identifier: 1..32 chars of letters, digits, '_' or '-'."""
    if not tok or len(tok) > MAX_ID_LEN:
        return False
    for ch in tok:
        if ch.isascii() and (ch.isalnum() or ch == "_" or ch == "-"):
            continue
        return False
    return True


def valid_region(tok):
    """Validate a region label using the same character class as identifiers."""
    return valid_id(tok)


def valid_name(text):
    """Validate a free-form display name with a bounded length and no control bytes."""
    if not text or len(text) > MAX_NAME_LEN:
        return False
    for ch in text:
        if ord(ch) < 32 or ord(ch) == 127:
            return False
    return True


def contains_token(tok, allowed):
    """Return True when tok appears in the allowed literal set."""
    for item in allowed:
        if item == tok:
            return True
    return False
