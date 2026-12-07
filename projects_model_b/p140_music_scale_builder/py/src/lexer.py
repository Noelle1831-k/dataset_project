"""Whitespace tokenizer and strict field decoders for the scale protocol."""
import re

_TOKEN = re.compile(r"[^ \t]+")


def tokenize_line(line):
    """Split one protocol line into non-empty whitespace tokens."""
    stripped = line.strip()
    if not stripped:
        return []
    return _TOKEN.findall(stripped)


def split_fields(tokens):
    """Decode key=value tokens, rejecting malformed or duplicate keys."""
    fields = {}
    for token in tokens:
        if "=" not in token:
            return None, "BAD_ARGS"
        key, value = token.split("=", 1)
        key = key.lower()
        if key == "" or value == "" or key in fields:
            return None, "BAD_ARGS"
        fields[key] = value
    return fields, None


def parse_int(value):
    """Parse an optional signed decimal without accepting junk."""
    if value is None:
        return None
    text = value.strip()
    if text.startswith("+"):
        text = text[1:]
    if text == "" or text == "-":
        return None
    digits = text[1:] if text.startswith("-") else text
    if not digits.isdigit():
        return None
    try:
        return int(text)
    except ValueError:
        return None


def bounded(value, low, high):
    """Return an integer inside an inclusive range, else None."""
    number = parse_int(value)
    if number is None or number < low or number > high:
        return None
    return number


def require_keys(fields, required, optional=()):
    """Check required keys and reject every key outside the command schema."""
    if fields is None:
        return False
    allowed = set(required) | set(optional)
    for key in fields:
        if key not in allowed:
            return False
    for key in required:
        if key not in fields:
            return False
    return True


def valid_token(text, limit, extra=""):
    """Validate compact identifiers used by scale and label fields."""
    if text is None or len(text) < 1 or len(text) > limit:
        return False
    for char in text:
        if not (char.isalnum() or char in "_-" or char in extra):
            return False
    return True
