"""Line tokenizer plus typed decoders for the Ninja Duel protocol."""
from typing import Dict, Iterable, List

MAX_LINE = 512
DIGITS = "0123456789"
ID_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")


class LexError(Exception):
    """Protocol failure carrying the canonical ERR code."""

    def __init__(self, code: str) -> None:
        super().__init__(code)
        self.code = code


def tokenize(line: str) -> List[str]:
    if len(line) > MAX_LINE:
        raise LexError("SYNTAX")
    return line.split()


def parse_pairs(tokens: List[str]) -> Dict[str, str]:
    pairs: Dict[str, str] = {}
    for token in tokens:
        if token.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        if not key or not value or key in pairs:
            raise LexError("SYNTAX")
        pairs[key] = value
    return pairs


def require_pairs(pairs: Dict[str, str], allowed: Iterable[str], required: Iterable[str]) -> None:
    allow = set(allowed)
    need = set(required)
    for key in pairs:
        if key not in allow:
            raise LexError("ARG")
    for key in need:
        if key not in pairs:
            raise LexError("ARG")


def decode_int(text: str, low: int, high: int) -> int:
    if not text:
        raise LexError("ARG")
    negative = text[0] == "-"
    body = text[1:] if negative else text
    if not body or any(ch not in DIGITS for ch in body):
        raise LexError("ARG")
    value = int(text)
    if value < low or value > high:
        raise LexError("ARG")
    return value


def decode_id(text: str) -> str:
    if not 1 <= len(text) <= 16:
        raise LexError("ARG")
    if any(ch not in ID_CHARS for ch in text):
        raise LexError("ARG")
    return text


def decode_choice(text: str, allowed: Iterable[str]) -> str:
    choices = set(allowed)
    if text not in choices:
        raise LexError("ARG")
    return text
