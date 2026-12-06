"""Strict tokenizer and integer/identifier validators for the tracker."""


class AppError(Exception):
    """Domain failure carrying a stable protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    stripped = line.strip()
    if not stripped:
        return []
    parts = stripped.split()
    return parts


def need_args(argv, count):
    if len(argv) != count:
        raise AppError("ERR ARGS")
    return argv


def parse_int(raw, low, high):
    if raw is None:
        raise AppError("ERR ARGS")
    text = raw.strip()
    if not text or len(text) > 12:
        raise AppError("ERR ARGS")
    sign = 1
    body = text
    if body[0] == "-":
        sign = -1
        body = body[1:]
    elif body[0] == "+":
        body = body[1:]
    if not body:
        raise AppError("ERR ARGS")
    for ch in body:
        if ch < "0" or ch > "9":
            raise AppError("ERR ARGS")
    value = sign * int(body)
    if value < low or value > high:
        raise AppError("ERR RANGE")
    return value


def parse_id(raw):
    if raw is None or len(raw) < 1 or len(raw) > 16:
        raise AppError("ERR ID")
    for ch in raw:
        letter = "a" <= ch <= "z" or "A" <= ch <= "Z"
        digit = "0" <= ch <= "9"
        if not letter and not digit and ch != "_":
            raise AppError("ERR ID")
    return raw


def parse_name(raw):
    if raw is None or len(raw) < 1 or len(raw) > 32:
        raise AppError("ERR NAME")
    for ch in raw:
        code = ord(ch)
        if code < 33 or code > 126:
            raise AppError("ERR NAME")
    return raw


def parse_status(raw):
    if raw == "OK":
        return True
    if raw == "SKIP":
        return False
    raise AppError("ERR ARGS")
