"""Token parsing and validation for the GraphicOrganizer protocol."""

import re

INT_RE = re.compile(r"^[+-]?\d+$")
ID_RE = re.compile(r"^[A-Za-z0-9_-]+$")


def split_fields(line):
    """Split a command line into whitespace-separated tokens."""
    return line.strip().split()


def parse_int(token, low, high):
    """Return (value, error). Integers are bounded and sign-aware."""
    if token is None or not INT_RE.match(token):
        return 0, "ARG"
    value = int(token, 10)
    if value < low or value > high:
        return 0, "ARG"
    return value, None


def valid_id(token):
    """Ids are compact, token-safe, and uniquely addressable."""
    if token is None or len(token) < 1 or len(token) > 24:
        return False
    return bool(ID_RE.match(token))


def valid_label(token):
    """Labels are deliberately single-token to preserve line grammar."""
    return token is not None and 1 <= len(token) <= 40


def parse_element(args):
    """Parse id/x/y/w/h/layer/label arguments shared by ADD and UPDATE."""
    if len(args) != 7:
        return None, "SYNTAX"
    ident = args[0]
    if not valid_id(ident):
        return None, "ARG"
    limits = [(-10000, 10000), (-10000, 10000), (1, 10000),
              (1, 10000), (0, 999)]
    nums = []
    for token, (low, high) in zip(args[1:6], limits):
        value, error = parse_int(token, low, high)
        if error is not None:
            return None, error
        nums.append(value)
    label = args[6]
    if not valid_label(label):
        return None, "ARG"
    item = {"id": ident, "x": nums[0], "y": nums[1], "w": nums[2],
            "h": nums[3], "layer": nums[4], "label": label}
    return item, None


def parse_layer(args):
    """Parse the optional LIST filter. A missing argument means all layers."""
    if len(args) == 0:
        return -1, None
    if len(args) != 1:
        return -1, "SYNTAX"
    if args[0] == "*":
        return -1, None
    value, error = parse_int(args[0], 0, 999)
    if error is not None:
        return -1, error
    return value, None


def parse_rank(args):
    """TOP requires exactly one bounded positive count."""
    if len(args) != 1:
        return 0, "SYNTAX"
    value, error = parse_int(args[0], 1, 100000)
    if error is not None:
        return 0, error
    return value, None
