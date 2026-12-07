import re

try:
    from .domain import DomainError, PLANS
except ImportError:
    from domain import DomainError, PLANS

CODE_RE = re.compile(r"^[A-Z0-9]{1,10}$")
INT_RE = re.compile(r"^-?[0-9]+$")


def tokenize(line):
    """Split a protocol line and reject overlong records."""
    if len(line) > 256:
        raise DomainError("SYNTAX")
    return line.split()


def expect(tokens, count):
    """Require an exact argument count after the command token."""
    if len(tokens) != count:
        raise DomainError("ARG")


def parse_code(raw):
    """Decode a canonical uppercase entity identifier."""
    if CODE_RE.match(raw) is None:
        raise DomainError("SYNTAX")
    return raw


def parse_int(raw, low, high):
    """Decode a bounded base-10 integer with explicit range errors."""
    if INT_RE.match(raw) is None:
        raise DomainError("SYNTAX")
    value = int(raw)
    if value < low or value > high:
        raise DomainError("RANGE")
    return value


def parse_plan(raw):
    """Decode one of the supported subscription tiers."""
    if raw not in PLANS:
        raise DomainError("PLAN")
    return raw


def parse_qty(raw):
    """Basket quantities are small positive integers."""
    return parse_int(raw, 1, 9)
