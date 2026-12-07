"""Line tokenizer and strict scalar decoders."""
import re

ID_RE = re.compile(r"[A-Za-z0-9_-]{1,16}")
MODES = ("fastest", "shortest", "balanced")


def tokens(line):
    """Split a command line into whitespace-delimited tokens."""
    return line.strip().split()


def command_of(parts):
    """Return uppercase command verb and argument tokens."""
    if not parts:
        return None, []
    return parts[0].upper(), parts[1:]


def decode_id(text):
    """Validate and return an entity identifier."""
    if text is None or ID_RE.fullmatch(text) is None:
        raise ValueError("SYNTAX")
    return text


def decode_int(text, low, high):
    """Parse a decimal integer within inclusive bounds."""
    if text is None or not re.fullmatch(r"-?[0-9]+", text):
        raise ValueError("SYNTAX")
    value = int(text)
    if value < low or value > high:
        raise ValueError("ARG")
    return value


def parse_kv(args, allowed):
    """Parse key=value arguments, rejecting unknown or duplicate keys."""
    out = {}
    for token in args:
        if "=" not in token:
            raise ValueError("SYNTAX")
        key, value = token.split("=", 1)
        if key not in allowed or key in out:
            raise ValueError("ARG")
        out[key] = value
    return out


def require(pairs, *names):
    """Fetch required decoded strings or raise a syntax error."""
    values = []
    for name in names:
        if name not in pairs:
            raise ValueError("ARG")
        values.append(pairs[name])
    return values


def decode_mode(text):
    """Validate a routing mode."""
    if text not in MODES:
        raise ValueError("ARG")
    return text
