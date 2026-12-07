"""Line tokenizer and primitive decoders for the travel CLI."""
from dataclasses import dataclass

COMMANDS = {"ADD", "UPDATE", "REMOVE", "ROLLBACK", "FILTER", "LEADERBOARD", "REPORT", "EXIT", "QUIT"}


@dataclass
class Command:
    """A parsed command name plus raw key/value fields."""
    name: str
    fields: dict
    error: str = ""


def _is_int_text(text):
    body = text[1:] if text.startswith("-") else text
    return bool(body) and body.isdigit() and body.isascii()


def decode_int(text, low, high):
    """Decode a strict base-10 integer and enforce an inclusive range."""
    if not _is_int_text(text):
        return None, "BAD_INT"
    value = int(text, 10)
    if value < low or value > high:
        return None, "RANGE"
    return value, ""


def decode_word(text, max_len):
    """Accept a compact ASCII identifier made of letters, digits, '_' or '-'."""
    if not text or len(text) > max_len:
        return None, "BAD_ARG"
    for ch in text:
        if not (ch.isascii() and (ch.isalnum() or ch in "_-")):
            return None, "BAD_ARG"
    return text, ""


def parse_fields(tokens):
    """Parse key=value tokens, rejecting malformed keys and duplicates."""
    fields = {}
    for token in tokens:
        if "=" not in token:
            return None, "SYNTAX"
        key, value = token.split("=", 1)
        if not key or not value or not key.isascii():
            return None, "SYNTAX"
        if key in fields:
            return None, "DUP_FIELD"
        fields[key] = value
    return fields, ""


def parse_line(raw):
    """Turn one raw line into a Command; blank lines return None."""
    text = raw.strip()
    if not text:
        return None
    tokens = text.split()
    name = tokens[0].upper()
    if name not in COMMANDS:
        return Command(name, {}, "BAD_CMD")
    fields, error = parse_fields(tokens[1:])
    return Command(name, fields or {}, error)
