"""Tokenization and primitive validation for the QuickSearch line protocol."""


def trim(text):
    """Remove surrounding ASCII whitespace without touching inner text."""
    return text.strip(" \t\r\n")


def tokenize(line):
    """Split a command line, honoring quoted arguments and backslash escapes."""
    tokens = []
    buf = []
    in_quote = False
    escaped = False
    for ch in line:
        if escaped:
            buf.append(ch)
            escaped = False
            continue
        if in_quote and ch == "\\":
            escaped = True
            continue
        if ch == '"':
            in_quote = not in_quote
            continue
        if not in_quote and (ch == " " or ch == "\t" or ch == "\r"):
            if buf:
                tokens.append("".join(buf))
                buf = []
            continue
        buf.append(ch)
    if escaped or in_quote:
        return None
    if buf:
        tokens.append("".join(buf))
    return tokens


def is_ascii_digits(text):
    """True only for a non-empty run of ASCII decimal digits."""
    if not text:
        return False
    for ch in text:
        if ch < "0" or ch > "9":
            return False
    return True


def parse_int(text):
    """Parse an optionally signed ASCII integer, or return None."""
    if not text:
        return None
    start = 0
    sign = 1
    if text[0] in "+-":
        if text[0] == "-":
            sign = -1
        start = 1
    body = text[start:]
    if not is_ascii_digits(body):
        return None
    value = sign * int(body)
    return value


def parse_uint(text):
    """Parse a non-negative decimal integer, or return None."""
    if not is_ascii_digits(text):
        return None
    return int(text)


def text_field(text, limit):
    """Trim and validate a textual field, returning None when invalid."""
    value = trim(text)
    if not value or len(value) > limit:
        return None
    return value
