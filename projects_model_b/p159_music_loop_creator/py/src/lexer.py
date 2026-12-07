"""Lexical line parsing and typed numeric validation for the loop CLI."""
from dataclasses import dataclass, field


class RuleError(Exception):
    """A recoverable protocol error carrying its canonical code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass
class Parsed:
    """A parsed command line: uppercase verb plus unique key/value fields."""

    command: str
    values: dict = field(default_factory=dict)


def tokenize(line):
    """Split a physical input line on ASCII whitespace."""
    return line.strip().split()


def parse_pairs(tokens):
    """Decode key=value tokens, rejecting malformed or duplicate keys."""
    pairs = {}
    for token in tokens:
        if token.count("=") != 1:
            raise RuleError("SYNTAX")
        key, raw = token.split("=", 1)
        if not key or not raw or key != key.lower():
            raise RuleError("SYNTAX")
        if key in pairs:
            raise RuleError("SYNTAX")
        pairs[key] = raw
    return pairs


def require(pairs, required, optional=()):
    """Validate the exact field vocabulary used by one command."""
    allowed = set(required) | set(optional)
    for key in pairs:
        if key not in allowed:
            raise RuleError("ARG")
    for key in required:
        if key not in pairs:
            raise RuleError("ARG")
    return pairs


def parse_int(raw, low, high):
    """Parse strict base-10 text and enforce an inclusive integer range."""
    body = raw[1:] if raw.startswith("-") else raw
    if not body or not body.isdigit():
        raise RuleError("TYPE")
    value = int(raw, 10)
    if value < low or value > high:
        raise RuleError("RANGE")
    return value


def parse_line(line):
    """Tokenize one input line and return a command with canonical fields."""
    tokens = tokenize(line)
    if not tokens:
        return Parsed("", {})
    return Parsed(tokens[0].upper(), parse_pairs(tokens[1:]))
