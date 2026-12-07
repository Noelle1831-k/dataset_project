"""Line tokenizer and primitive validation helpers."""


def tokenize(line):
    text = line.strip()
    if not text:
        return []
    return text.split()


def parse_int(tok):
    if tok is None:
        return None
    body = tok
    sign = 1
    if body.startswith("-"):
        sign = -1
        body = body[1:]
    elif body.startswith("+"):
        body = body[1:]
    if not body:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    return sign * int(body)


def in_range(value, low, high):
    if value is None:
        return False
    return value >= low and value <= high


def valid_name(tok):
    if tok is None:
        return False
    if len(tok) == 0 or len(tok) > 48:
        return False
    for ch in tok:
        if not ch.isascii():
            return False
        ok = ch.isalnum() or ch == "_" or ch == "-"
        if not ok:
            return False
    return True


def upper_command(tok):
    if tok is None:
        return ""
    return tok.upper()


def parse_args(line, expected):
    """Return (upper_command, argv) or None when arity is wrong."""
    parts = tokenize(line)
    if not parts:
        return None
    cmd = upper_command(parts[0])
    args = parts[1:]
    if len(args) != expected:
        return None
    return cmd, args
