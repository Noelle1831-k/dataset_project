"""Line tokenizer and strict integer argument parsing helpers."""

MAX_DIGITS = 9


def tokenize(line):
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def cmd_name(tokens):
    if not tokens:
        return ""
    return tokens[0].upper()


def parse_int(tok):
    """Parse an optional-sign decimal integer without overflow surprises."""
    if tok is None or len(tok) == 0:
        return (False, 0)
    i = 0
    sign = 1
    if tok[0] == "+" or tok[0] == "-":
        if tok[0] == "-":
            sign = -1
        i = 1
    if i >= len(tok):
        return (False, 0)
    value = 0
    digits = 0
    while i < len(tok):
        ch = tok[i]
        if ch < "0" or ch > "9":
            return (False, 0)
        value = value * 10 + (ord(ch) - 48)
        digits += 1
        if digits > MAX_DIGITS:
            return (False, 0)
        i += 1
    return (True, sign * value)


def arg_int(tokens, idx):
    if idx >= len(tokens):
        return (False, 0)
    return parse_int(tokens[idx])


def in_range(value, low, high):
    return value >= low and value <= high


def has_args(tokens, count):
    """True when the command carries exactly `count` argument tokens."""
    return len(tokens) - 1 == count


def err(code):
    return "ERR " + code
