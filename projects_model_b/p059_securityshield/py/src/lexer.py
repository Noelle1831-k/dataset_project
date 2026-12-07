"""Line tokenizer and strict scalar decoders for the SecurityShield protocol."""
from __future__ import annotations


class CommandError(Exception):
    """A recoverable protocol error carrying a stable ERR code."""

    def __init__(self, code: str):
        self.code = code
        super().__init__(code)


def tokenize(line: str) -> list[str]:
    """Split a command line on ASCII/whitespace boundaries."""
    return line.strip().split()


def decode_int(token: str, low: int, high: int, code: str = "BAD_ARG") -> int:
    """Decode an unsigned base-10 integer inside the inclusive bounds."""
    if not token or any(ch < "0" or ch > "9" for ch in token):
        raise CommandError(code)
    if len(token) > 1 and token[0] == "0":
        raise CommandError(code)
    value = int(token)
    if value < low or value > high:
        raise CommandError(code)
    return value


def decode_word(token: str, allowed: tuple[str, ...], code: str) -> str:
    """Return a token only when it belongs to an explicit vocabulary."""
    if token not in allowed:
        raise CommandError(code)
    return token


def decode_options(tokens: list[str]) -> dict[str, str]:
    """Parse key=value options, rejecting malformed keys and duplicates."""
    options: dict[str, str] = {}
    for token in tokens:
        if token.count("=") != 1:
            raise CommandError("BAD_OPTION")
        key, value = token.split("=", 1)
        if not key or not value or key in options:
            raise CommandError("BAD_OPTION")
        options[key] = value
    return options
