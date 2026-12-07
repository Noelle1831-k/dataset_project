"""Tokenization, integer parsing and enum validation for BattleZone."""

import re

ID_RE = re.compile(r"^[A-Za-z0-9_]{1,24}$")
INT_RE = re.compile(r"^-?[0-9]+$")
TEAMS = ("A", "B")
TYPES = ("LT", "MT", "HT")
KINDS = ("REP", "AMMO", "SHLD")


class EngineError(Exception):
    """A protocol-visible failure that leaves the arena unchanged."""

    def __init__(self, code, detail=""):
        super().__init__(code)
        self.code = code
        self.detail = detail


def parse_command(line):
    """Split a line into an uppercase verb and its raw argument tokens."""
    pieces = line.strip().split()
    if not pieces:
        return "", []
    return pieces[0].upper(), pieces[1:]


def parse_int(token, low, high):
    """Parse a canonical base-10 integer inside an inclusive range."""
    if not INT_RE.fullmatch(token):
        raise EngineError("ARG")
    value = int(token)
    if value < low or value > high:
        raise EngineError("ARG")
    return value


def parse_id(token):
    """Validate and return an entity identifier without changing its case."""
    if not ID_RE.fullmatch(token):
        raise EngineError("ID")
    return token


def parse_team(token):
    value = token.upper()
    if value not in TEAMS:
        raise EngineError("TEAM")
    return value


def parse_type(token):
    value = token.upper()
    if value not in TYPES:
        raise EngineError("TYPE")
    return value


def parse_kind(token):
    value = token.upper()
    if value not in KINDS:
        raise EngineError("KIND")
    return value


def expect_args(args, count):
    """Require an exact argument count, reporting a syntax failure."""
    if len(args) != count:
        raise EngineError("SYNTAX")
