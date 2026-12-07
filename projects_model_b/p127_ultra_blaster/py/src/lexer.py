"""Tokenizer and strict scalar decoders for the command stream."""

from typing import Dict, Optional, Tuple


class LexError(Exception):
    """Raised when a line cannot be lexed into a command and arguments."""


def tokenize(line: str) -> Optional[Tuple[str, Dict[str, str]]]:
    """Split a non-blank line into an upper-case verb and key=value args."""
    text = line.strip()
    if not text:
        return None
    pieces = text.split()
    command = pieces[0].upper()
    if not command.isalpha():
        raise LexError("ERR SYNTAX")
    args: Dict[str, str] = {}
    for piece in pieces[1:]:
        if piece.count("=") != 1:
            raise LexError("ERR SYNTAX")
        key, value = piece.split("=")
        key = key.lower()
        if not key or not value or not key.isalpha() or key in args:
            raise LexError("ERR SYNTAX")
        args[key] = value
    return command, args


def int_arg(args: Dict[str, str], key: str, default: int, low: int, high: int) -> int:
    """Decode an integer argument, applying inclusive bounds."""
    raw = args.get(key)
    if raw is None:
        return default
    if raw.startswith("+") or raw.count("-") > 1:
        raise LexError("ERR ARG " + key)
    try:
        value = int(raw, 10)
    except ValueError:
        raise LexError("ERR ARG " + key)
    if value < low or value > high:
        raise LexError("ERR ARG " + key)
    return value


def choice_arg(args: Dict[str, str], key: str, default: str,
               allowed: Tuple[str, ...]) -> str:
    """Decode an enumerated lower-case argument."""
    value = args.get(key, default).lower()
    if value not in allowed:
        raise LexError("ERR ARG " + key)
    return value


def string_arg(args: Dict[str, str], key: str, default: str) -> str:
    """Return a raw string argument, rejecting an explicitly empty value."""
    value = args.get(key, default)
    if not value:
        raise LexError("ERR ARG " + key)
    return value


def no_extra_args(args: Dict[str, str], allowed: Tuple[str, ...]) -> None:
    """Reject keys that the selected command does not understand."""
    for key in args:
        if key not in allowed:
            raise LexError("ERR ARG " + key)
