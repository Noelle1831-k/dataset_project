"""Strict token and integer parsing shared by every planner command."""


def parse_int(token, low, high):
    """Parse one optional-sign decimal token inside an inclusive range."""
    if token is None or token == "":
        return None
    sign = 1
    body = token
    if body[0] == "+":
        body = body[1:]
    elif body[0] == "-":
        sign = -1
        body = body[1:]
    if body == "":
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = sign * int(body)
    if value < low or value > high:
        return None
    return value


def parse_name(token):
    """Accept a compact identifier-like skill name."""
    if token is None or len(token) < 1 or len(token) > 31:
        return None
    for ch in token:
        letter = ("a" <= ch <= "z") or ("A" <= ch <= "Z")
        digit = "0" <= ch <= "9"
        if not (letter or digit or ch == "_" or ch == "-"):
            return None
    return token


def split_command(line):
    """Split a raw line into an uppercase verb and its argument tokens."""
    parts = line.split()
    if not parts:
        return None
    verb = parts[0].upper()
    return verb, parts[1:]


def parse_command(line):
    """Return a command tuple or None for blank/whitespace input."""
    return split_command(line)
