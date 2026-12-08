"""Lexical decoding and bounds checks for the line protocol."""
import re

LOOP_ID_RE = re.compile(r"^[a-z][a-z0-9_]{0,11}$")


class InputError(Exception):
    """A recoverable protocol error carrying its output code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split one command line on arbitrary whitespace."""
    return line.strip().split()


def parse_int(token, low, high):
    """Decode a base-10 integer and enforce an inclusive range."""
    try:
        value = int(token)
    except ValueError:
        raise InputError("ERR SYNTAX")
    if value < low or value > high:
        raise InputError("ERR ARG")
    return value


def parse_loop_id(token):
    """Validate a short, stable loop identifier."""
    if not LOOP_ID_RE.match(token):
        raise InputError("ERR ARG")
    return token


def parse_quality(token, choices):
    """Validate a chord quality against the domain vocabulary."""
    if token not in choices:
        raise InputError("ERR ARG")
    return token


def expect_arity(tokens, count):
    """Reject a command with too many or too few tokens."""
    if len(tokens) != count:
        raise InputError("ERR SYNTAX")
