"""Token decoding, numeric bounds and command syntax for the CLI protocol."""
import re

MAX_ID = 999999
MAX_SIZE = 2147483647
MAX_K = 100
MAX_STEPS = 10000
CATEGORY_RE = re.compile(r"[a-z][a-z0-9_]{0,31}")


class LexError(Exception):
    """Carries a stable protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def _uint(token, lo, hi):
    if not token.isdigit():
        raise LexError("ARG")
    value = int(token)
    if value < lo or value > hi:
        raise LexError("ARG")
    return value


def _category(token, wildcard=False):
    if wildcard and token == "*":
        return token
    if len(token) > 32 or CATEGORY_RE.fullmatch(token) is None:
        raise LexError("ARG")
    return token


def _path(token):
    if len(token) > 64 or any(ch.isspace() for ch in token):
        raise LexError("ARG")
    return token


def parse_line(line):
    """Return a decoded request dict, or None for a blank line."""
    parts = line.split()
    if not parts:
        return None
    cmd = parts[0].upper()
    if cmd in ("EXIT", "QUIT"):
        if len(parts) != 1:
            raise LexError("SYNTAX")
        return {"cmd": "EXIT", "args": []}
    counts = {"REGISTER": 4, "UPDATE": 3, "REMOVE": 1, "FILTER": 3,
              "LEADERBOARD": 1, "REPORT": 0, "ROLLBACK": 1}
    if cmd not in counts or len(parts) - 1 != counts[cmd]:
        raise LexError("SYNTAX")
    if cmd == "REGISTER":
        args = [_uint(parts[1], 1, MAX_ID), _path(parts[2]),
                _uint(parts[3], 0, MAX_SIZE), _category(parts[4])]
    elif cmd == "UPDATE":
        args = [_uint(parts[1], 1, MAX_ID), _uint(parts[2], 0, MAX_SIZE),
                _category(parts[3])]
    elif cmd == "REMOVE":
        args = [_uint(parts[1], 1, MAX_ID)]
    elif cmd == "FILTER":
        lo, hi = _uint(parts[2], 0, MAX_SIZE), _uint(parts[3], 0, MAX_SIZE)
        if lo > hi:
            raise LexError("ARG")
        args = [_category(parts[1], True), lo, hi]
    elif cmd == "LEADERBOARD":
        args = [_uint(parts[1], 1, MAX_K)]
    elif cmd == "ROLLBACK":
        args = [_uint(parts[1], 0, MAX_STEPS)]
    else:
        args = []
    return {"cmd": cmd, "args": args}
