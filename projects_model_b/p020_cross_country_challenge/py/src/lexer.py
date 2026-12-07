"""Line tokenizer plus typed numeric/bounds decoding shared by every command."""

import re

SYNTAX = "ERR SYNTAX"
BAD_ARG = "ERR ARG"
DUP = "ERR DUP"
NOT_FOUND = "ERR NOT_FOUND"
EMPTY = "ERR EMPTY"
LIMIT = "ERR LIMIT"

_ID_RE = re.compile("^[A-Za-z][A-Za-z0-9_]{0,11}$")
_INT_RE = re.compile("^[+-]?[0-9]+$")


class Line(object):
    """A single parsed input line: verb plus positional arguments."""

    def __init__(self, verb, args):
        self.verb = verb
        self.args = args

    def arity(self):
        return len(self.args)


def split_tokens(text):
    """Split on whitespace; empty or comment-only lines yield no tokens."""
    stripped = text.strip()
    if not stripped or stripped.startswith("#"):
        return []
    return stripped.split()


def parse_line(text):
    """Turn raw text into a Line, or None when nothing must be evaluated."""
    tokens = split_tokens(text)
    if not tokens:
        return None
    return Line(tokens[0].upper(), tokens[1:])


def is_valid_id(text):
    """Vehicle identifiers: leading letter, then up to 11 alphanumerics."""
    return bool(_ID_RE.match(text))


def parse_int(text, low, high):
    """Decode one bounded integer; returns (value, error) with error or None."""
    if not _INT_RE.match(text):
        return None, BAD_ARG
    value = int(text)
    if value < low or value > high:
        return None, BAD_ARG
    return value, None


def check_arity(line, expected):
    """Guard clause for fixed-arity verbs."""
    if line.arity() != expected:
        return SYNTAX
    return None
