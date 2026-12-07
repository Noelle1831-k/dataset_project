"""Line tokenizer and strict scalar parsers for the loot tracker engine."""

DIGITS = "0123456789"
TOKEN_EXTRA = "_-"
MAX_DIGITS = 12


def is_digit(ch):
    """Return True only for ASCII decimal digits."""
    for d in DIGITS:
        if ch == d:
            return True
    return False


def parse_int(text):
    """Strict optional-sign integer parse; returns None when malformed."""
    if text is None or len(text) == 0:
        return None
    start = 0
    if text[0] == "-":
        start = 1
    if start >= len(text):
        return None
    if len(text) - start > MAX_DIGITS:
        return None
    seen = 0
    for i in range(start, len(text)):
        if not is_digit(text[i]):
            return None
        seen += 1
    if seen == 0:
        return None
    return int(text)


def is_token(text):
    """Item names and categories must be short ASCII word tokens."""
    if text is None or len(text) == 0 or len(text) > 24:
        return False
    for ch in text:
        if is_digit(ch) or ("a" <= ch <= "z") or ("A" <= ch <= "Z"):
            continue
        if ch in TOKEN_EXTRA:
            continue
        return False
    return True


def in_range(value, low, high):
    """Inclusive integer range guard used by every command handler."""
    if value is None:
        return False
    return low <= value <= high


def tokenize(line):
    """Split a raw protocol line on runs of spaces and tabs."""
    out = []
    cur = ""
    for ch in line:
        if ch == " " or ch == "\t" or ch == "\r":
            if len(cur) > 0:
                out.append(cur)
                cur = ""
        else:
            cur += ch
    if len(cur) > 0:
        out.append(cur)
    return out


def parse_command(line):
    """Return (uppercased command, remaining raw tokens)."""
    parts = tokenize(line)
    if len(parts) == 0:
        return ("", [])
    return (parts[0].upper(), parts[1:])


def parse_fields(tokens, count):
    """Return `count` integers or None when arity/structure is wrong."""
    if len(tokens) != count:
        return None
    values = []
    for i in range(count):
        num = parse_int(tokens[i])
        if num is None:
            return None
        values.append(num)
    return values


def lower_ascii(text):
    """Locale-free case fold used by name search."""
    out = ""
    for ch in text:
        if "A" <= ch <= "Z":
            out += chr(ord(ch) + 32)
        else:
            out += ch
    return out
