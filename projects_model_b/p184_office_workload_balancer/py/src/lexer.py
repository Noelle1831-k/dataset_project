"""Token decoding and strict argument validation for the OWB line protocol."""


class CommandError(Exception):
    """Carries the stable error code emitted to stdout."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a non-blank line into a command and a key=value dictionary."""
    parts = line.strip().split()
    if not parts:
        return None
    command = parts[0].upper()
    args = {}
    for part in parts[1:]:
        if "=" not in part:
            raise CommandError("SYNTAX")
        key, value = part.split("=", 1)
        key = key.lower()
        if not key or not value or key in args:
            raise CommandError("SYNTAX")
        args[key] = value
    return command, args


def as_int(raw, low=None, high=None):
    """Decode a strict ASCII base-10 integer and enforce inclusive bounds."""
    digits = raw[1:] if raw[:1] in ("+", "-") else raw
    if not digits or not all("0" <= ch <= "9" for ch in digits):
        raise CommandError("ARG")
    try:
        value = int(raw)
    except (TypeError, ValueError):
        raise CommandError("ARG")
    if low is not None and value < low:
        raise CommandError("RANGE")
    if high is not None and value > high:
        raise CommandError("RANGE")
    return value


def as_id(raw, label="id"):
    """Validate a short identifier made of letters, digits, '-' or '_'."""
    if len(raw) < 1 or len(raw) > 31:
        raise CommandError("ARG")
    if not all(ch.isalnum() or ch in "-_" for ch in raw):
        raise CommandError("ARG")
    if raw.startswith("-"):
        raise CommandError("ARG")
    return raw


def as_name(raw):
    """Validate a compact display name."""
    if len(raw) < 1 or len(raw) > 40 or any(ch.isspace() for ch in raw):
        raise CommandError("ARG")
    return raw


def as_status(raw):
    """Decode only the two supported task states."""
    status = raw.upper()
    if status not in ("OPEN", "DONE"):
        raise CommandError("ARG")
    return status


def require(args, *keys):
    """Return values for required keys or raise a syntax-oriented error."""
    values = []
    for key in keys:
        if key not in args:
            raise CommandError("SYNTAX")
        values.append(args[key])
    return values


def reject_extra(args, allowed):
    """Reject unknown keys so malformed commands cannot silently pass."""
    if any(key not in allowed for key in args):
        raise CommandError("SYNTAX")
