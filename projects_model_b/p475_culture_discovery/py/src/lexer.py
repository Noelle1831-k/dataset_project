"""Tokenizer and primitive validators for the culture line protocol."""


class LexError(Exception):
    """Raised when a line cannot be decoded into canonical fields."""


def parse_line(line):
    """Split one input line into an upper-case command and key/value pairs."""
    stripped = line.strip()
    if not stripped:
        return "", {}
    parts = stripped.split()
    command = parts[0].upper()
    fields = {}
    for token in parts[1:]:
        if "=" not in token:
            raise LexError("expected key=value")
        key, value = token.split("=", 1)
        if not key or not value or key in fields:
            raise LexError("bad field")
        fields[key] = value
    return command, fields


def check_keys(fields, allowed):
    """Reject keys outside a command's closed vocabulary."""
    for key in fields:
        if key not in allowed:
            raise LexError("unknown field")


def parse_slug(text, width=16):
    """Validate and return a compact identifier or title token."""
    if not 1 <= len(text) <= width:
        raise LexError("slug width")
    for char in text:
        if not (char.isalnum() or char in "_-"):
            raise LexError("slug character")
    return text


def parse_int(text, minimum=None, maximum=None):
    """Decode a signed decimal integer and apply inclusive bounds."""
    body = text[1:] if text.startswith("-") else text
    if not body or not body.isdigit() or text.startswith("+"):
        raise LexError("integer syntax")
    value = int(text, 10)
    if minimum is not None and value < minimum:
        raise LexError("integer low")
    if maximum is not None and value > maximum:
        raise LexError("integer high")
    return value


def parse_tags(text):
    """Decode `-` or a comma list into an ordered tuple of unique tags."""
    if text == "-":
        return ()
    parts = text.split(",")
    if not parts or len(parts) > 4:
        raise LexError("tag count")
    result = []
    for part in parts:
        tag = parse_slug(part, 12)
        if tag == "-" or tag in result:
            raise LexError("tag duplicate")
        result.append(tag)
    return tuple(result)
