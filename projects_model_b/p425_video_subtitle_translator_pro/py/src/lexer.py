from dataclasses import dataclass

MAX_INT = 2147483647


@dataclass
class Parsed:
    command: str
    args: dict
    error: str = None


def is_ascii_digit(ch):
    return "0" <= ch <= "9"


def parse_uint(text, maximum=MAX_INT):
    if not text or len(text) > 12:
        return None
    for ch in text:
        if not is_ascii_digit(ch):
            return None
    value = int(text)
    if value < 0 or value > maximum:
        return None
    return value


def parse_id(text):
    if not text or len(text) > 16:
        return None
    for ch in text:
        if not (ch.isascii() and (ch.isalnum() or ch in "_-")):
            return None
    return text


def parse_lang(text):
    if len(text) != 2:
        return None
    if not text.isascii() or not text.isalpha() or not text.isupper():
        return None
    return text


def parse_line(text):
    stripped = text.strip()
    if not stripped:
        return Parsed("", {}, None)
    tokens = stripped.split()
    command = tokens[0]
    args = {}
    for token in tokens[1:]:
        if "=" not in token:
            return Parsed(command, {}, "SYNTAX")
        pieces = token.split("=")
        if len(pieces) != 2:
            return Parsed(command, {}, "SYNTAX")
        key = pieces[0].lower()
        value = pieces[1]
        if not key or not value:
            return Parsed(command, {}, "ARG")
        if key in args:
            return Parsed(command, {}, "ARG")
        args[key] = value
    return Parsed(command, args, None)


def require_keys(args, required):
    for key in required:
        if key not in args:
            return "ARG"
    return None


def reject_extra(args, allowed):
    for key in args:
        if key not in allowed:
            return "ARG"
    return None
