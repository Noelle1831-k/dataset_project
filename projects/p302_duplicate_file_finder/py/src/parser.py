"""Token and scalar parsing helpers for the line protocol."""

MAX_SIZE = 1000000000
MAX_ID = 1000000000


def tokens(line):
    return line.split()


def parse_id(text):
    """Return a positive id, or None when the token is invalid."""
    if not text:
        return None
    try:
        value = int(text)
    except ValueError:
        return None
    if value < 1 or value > MAX_ID:
        return None
    return value


def parse_size(text):
    """Return a non-negative byte count, or None."""
    if not text:
        return None
    try:
        value = int(text)
    except ValueError:
        return None
    if value < 0 or value > MAX_SIZE:
        return None
    return value


def parse_record(args):
    """Parse ADD/UPDATE arguments into a canonical record dictionary."""
    if len(args) != 5:
        return None
    ident = parse_id(args[0])
    size = parse_size(args[2])
    if ident is None or size is None:
        return None
    if not args[1] or not args[3] or not args[4]:
        return None
    return {
        "id": ident,
        "name": args[1],
        "size": size,
        "hash": args[3],
        "dir": args[4],
    }


def valid_kind(text):
    return text in ("content", "name", "size")
