"""Line tokenization and scalar validation helpers."""
import re

ID_RE = re.compile(r"^[A-Za-z0-9_-]{1,16}$")
NUM_RE = re.compile(r"^-?\d+$")
KIND_RE = re.compile(r"^(hotel|restaurant|sport|spa)$")


def tokenize(line):
    """Split a command line into an uppercase verb and key=value pairs."""
    parts = line.strip().split()
    if not parts:
        return "", {}, None
    cmd = parts[0].upper()
    args = {}
    for part in parts[1:]:
        if "=" not in part:
            return "", {}, "SYNTAX"
        key, value = part.split("=", 1)
        if not key or not value or key in args:
            return "", {}, "SYNTAX"
        args[key] = value
    return cmd, args, None


def parse_int(value, low, high):
    """Parse a bounded decimal integer without float conversion."""
    if not NUM_RE.match(value):
        return None, "RANGE"
    number = int(value)
    if number < low or number > high:
        return None, "RANGE"
    return number, None


def parse_id(value):
    """Validate a compact facility identifier."""
    if not ID_RE.match(value):
        return None, "ID"
    return value, None


def parse_kind(value):
    """Validate a facility category token."""
    if not KIND_RE.match(value):
        return None, "KIND"
    return value, None


def require(args, keys):
    """Report the first missing required key."""
    for key in keys:
        if key not in args:
            return "MISSING"
    return None


def only(args, keys):
    """Reject keys outside a command's exact schema."""
    for key in args:
        if key not in keys:
            return "ARG"
    return None
