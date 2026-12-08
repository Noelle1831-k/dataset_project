"""Line tokenizer, strict integer decoding and shared scalar helpers."""

MAX_I64 = 9223372036854775807


class Token:
    """One whitespace-delimited piece of a protocol line."""

    __slots__ = ("raw", "key", "value")

    def __init__(self, raw):
        self.raw = raw
        if "=" in raw:
            self.key, self.value = raw.split("=", 1)
        else:
            self.key, self.value = raw, None


def split_line(line):
    """Split a raw protocol line into tokens, ignoring repeated blanks."""
    return [Token(part) for part in line.strip().split()]


def parse_int(text):
    """Decode a strict base-10 signed 64-bit integer, or None when malformed."""
    if text is None or text == "":
        return None
    body = text[1:] if text[0] in "+-" else text
    if not body or not body.isdigit():
        return None
    value = int(text, 10)
    if value > MAX_I64 or value < -MAX_I64:
        return None
    return value


def parse_args(tokens):
    """Collect a command word plus its `key=value` parameters."""
    command = ""
    params = {}
    for token in tokens:
        if token.value is None:
            if not command:
                command = token.raw.upper()
            else:
                params.setdefault("__flags__", []).append(token.raw)
        else:
            params[token.key.lower()] = token.value
    return command, params


def arg_int(params, name):
    """Return `(value, ok)` for one integer parameter."""
    value = parse_int(params.get(name))
    return (value, value is not None)


def arg_text(params, name):
    """Return a trimmed lowercase parameter value or an empty string."""
    return (params.get(name) or "").strip().lower()


def idiv(a, b):
    """Integer division truncated toward zero, identical across runtimes."""
    if b == 0:
        return 0
    quotient = abs(a) // abs(b)
    if (a < 0) != (b < 0):
        return -quotient
    return quotient


def clamp(value, low, high):
    """Bound an integer inside the inclusive range `[low, high]`."""
    if value < low:
        return low
    if value > high:
        return high
    return value
