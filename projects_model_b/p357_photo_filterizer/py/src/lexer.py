"""Line tokenizer and typed decoders for the photo studio protocol."""


class ParseError(Exception):
    """Raised when a protocol line cannot be decoded."""

    def __init__(self, code, message="invalid line"):
        super().__init__(message)
        self.code = code


def is_blank(line):
    """Return True when a line has no non-whitespace content."""
    return line.strip() == ""


def decode_int(text, low, high, code="ARG"):
    """Decode a plain decimal integer and enforce an inclusive range."""
    if text is None or text == "":
        raise ParseError("ARG", "missing integer")
    body = text[1:] if text.startswith("-") else text
    if body == "" or not body.isdigit():
        raise ParseError(code, "integer expected")
    if len(body) > 1 and body[0] == "0":
        raise ParseError(code, "leading zero")
    value = int(text)
    if value < low or value > high:
        raise ParseError("RANGE", "integer out of range")
    return value


def decode_id(text):
    """Validate a compact photo identifier."""
    if text is None or not (1 <= len(text) <= 20):
        raise ParseError("ARG", "bad id length")
    allowed = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")
    if any(ch not in allowed for ch in text):
        raise ParseError("ARG", "bad id character")
    return text


def decode_word(text):
    """Validate a lowercase protocol word."""
    if text is None or text == "" or len(text) > 24:
        raise ParseError("ARG", "word expected")
    if any(ch not in "abcdefghijklmnopqrstuvwxyz" for ch in text):
        raise ParseError("ARG", "lowercase word expected")
    return text


def parse_line(line):
    """Split a command line into (command, key/value mapping)."""
    pieces = line.strip().split()
    if not pieces:
        raise ParseError("EMPTY", "empty command")
    command = pieces[0].upper()
    if any(ch not in "ABCDEFGHIJKLMNOPQRSTUVWXYZ" for ch in command):
        raise ParseError("SYNTAX", "bad command token")
    fields = {}
    for piece in pieces[1:]:
        if piece.count("=") != 1:
            raise ParseError("SYNTAX", "key=value expected")
        key, value = piece.split("=", 1)
        if key == "" or value == "" or not key.isalpha() or not key.islower():
            raise ParseError("SYNTAX", "bad key or value")
        if key in fields:
            raise ParseError("DUPLICATE", "duplicate key")
        fields[key] = value
    return command, fields
