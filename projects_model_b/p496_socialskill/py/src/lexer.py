"""Line tokenizer and typed argument decoders for the SocialSkill protocol."""

import re

_INT_RE = re.compile(r"^-?[0-9]+$")
_ID_RE = re.compile(r"^[A-Za-z0-9_-]{1,24}$")
_NAME_RE = re.compile(r"^[A-Za-z0-9_-]{1,32}$")


class ProtocolError(Exception):
    """Carries a stable ERR code through command handlers."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split one trimmed input line into non-empty tokens."""
    return line.strip().split()


def parse_pairs(tokens, required, optional=()):
    """Validate key=value tokens against exact required and optional key sets."""
    allowed = set(required) | set(optional)
    out = {}
    for token in tokens:
        if "=" not in token:
            raise ProtocolError("ARGS")
        key, value = token.split("=", 1)
        if not key or not value or key not in allowed or key in out:
            raise ProtocolError("ARGS")
        out[key] = value
    if any(key not in out for key in required):
        raise ProtocolError("ARGS")
    return out


def parse_int(raw):
    """Decode a strict base-10 integer token."""
    if not _INT_RE.match(raw):
        raise ProtocolError("VALUE")
    try:
        return int(raw)
    except ValueError as exc:
        raise ProtocolError("VALUE") from exc


def valid_id(raw):
    """Validate a user id and return it unchanged."""
    if not _ID_RE.match(raw):
        raise ProtocolError("VALUE")
    return raw


def valid_name(raw):
    """Validate a display-name token and return it unchanged."""
    if not _NAME_RE.match(raw):
        raise ProtocolError("VALUE")
    return raw
