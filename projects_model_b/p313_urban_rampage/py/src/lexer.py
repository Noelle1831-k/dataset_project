"""Line tokenizer and typed value decoders for the campaign protocol."""

from dataclasses import dataclass, field

MAX_TOKEN = 32


@dataclass
class ParsedLine:
    """Outcome of tokenizing one protocol line."""

    ok: bool
    command: str = ""
    args: dict = field(default_factory=dict)
    code: str = ""
    detail: str = ""


def is_scalar(text):
    """Accept short alphanumeric identifiers with dash/underscore."""
    if not text or len(text) > MAX_TOKEN:
        return False
    for ch in text:
        if not (ch.isalnum() or ch in "_-"):
            return False
    return True


def parse_line(raw):
    """Split `<CMD> key=value ...` into a parsed line or a syntax error."""
    text = raw.strip()
    if not text:
        return ParsedLine(ok=False)
    parts = text.split()
    command = parts[0].upper()
    if not command.isalpha():
        return ParsedLine(False, code="ERR SYNTAX", detail="command")
    args = {}
    for token in parts[1:]:
        if "=" not in token:
            return ParsedLine(False, code="ERR SYNTAX", detail="token=%s" % token)
        key, _, value = token.partition("=")
        if not key or not value or key in args:
            return ParsedLine(False, code="ERR SYNTAX", detail="token=%s" % token)
        args[key] = value
    return ParsedLine(True, command=command, args=args)


def require_int(args, key, low, high):
    """Decode a bounded integer argument; returns (ok, value, code)."""
    if key not in args:
        return (False, 0, "ERR ARG " + key)
    raw = args[key]
    body = raw[1:] if raw.startswith("-") else raw
    if not body.isdigit() or not body:
        return (False, 0, "ERR ARG " + key)
    value = int(raw)
    if value < low or value > high:
        return (False, 0, "ERR RANGE " + key)
    return (True, value, "")


def require_id(args, key="id"):
    """Decode a scalar identifier argument; returns (ok, value, code)."""
    if key not in args:
        return (False, "", "ERR ARG " + key)
    raw = args[key]
    if not is_scalar(raw):
        return (False, "", "ERR ARG " + key)
    return (True, raw, "")


def require_track(args, allowed):
    """Decode a track name constrained to the allowed tuple."""
    if "track" not in args:
        return (False, "", "ERR ARG track")
    raw = args["track"]
    if raw not in allowed:
        return (False, "", "ERR RANGE track")
    return (True, raw, "")


def reject_unknown(args, allowed):
    """Return the first unrecognized key, or None when the shape is clean."""
    for key in args:
        if key not in allowed:
            return key
    return None
