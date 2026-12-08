"""Lexical helpers for a line-oriented colony command stream."""
import re

IDENT_RE = re.compile(r"^[a-z][a-z0-9_]{2,11}$")
INT_RE = re.compile(r"^-?(0|[1-9][0-9]*)$")


def tokenize(line):
    """Split a command line into whitespace-delimited tokens."""
    return line.split()


def parse_int(token, low, high):
    """Decode a canonical decimal integer and enforce an inclusive range."""
    if not INT_RE.fullmatch(token):
        return False, 0, "SYNTAX"
    value = int(token)
    if value < low or value > high:
        return False, 0, "RANGE"
    return True, value, ""


def parse_id(token):
    """Validate a planetary identifier."""
    if not IDENT_RE.fullmatch(token):
        return False, ""
    return True, token


def parse_choice(token, choices):
    """Accept only one of the supplied canonical words."""
    if token not in choices:
        return False, ""
    return True, token
