"""Line tokenizer and strict command decoder."""
import re

ARITY = {
    "DEFINE": (5, 5), "UPDATE": (3, 3), "REMOVE": (1, 1),
    "ROLLBACK": (0, 1), "FILTER": (1, 2), "LEADERBOARD": (1, 1),
    "REPORT": (0, 0), "INSPECT": (1, 1), "EXIT": (0, 0), "QUIT": (0, 0),
}
INT_RE = re.compile(r"[+-]?\d+\Z")
INT64_MIN = -(2 ** 63)
INT64_MAX = 2 ** 63 - 1


def tokenize(line):
    """Split a protocol line into raw tokens."""
    return line.strip().split()


def parse_int(token):
    """Decode a complete signed decimal integer or return None."""
    if token is None or INT_RE.fullmatch(token) is None:
        return None
    value = int(token)
    if value < INT64_MIN or value > INT64_MAX:
        return None
    return value


def decode(line):
    """Return (name, args), () for blank input, or None on malformed arity."""
    toks = tokenize(line)
    if not toks:
        return ("", [])
    name = toks[0]
    args = toks[1:]
    rule = ARITY.get(name)
    if rule is not None and not (rule[0] <= len(args) <= rule[1]):
        return None
    return (name, args)
