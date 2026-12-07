"""Line tokenizer and typed decoders for the campaign protocol."""
import re

KEY_RE = re.compile(r"^[a-z_]{1,16}$")
ID_RE = re.compile(r"^[a-z0-9_-]{1,16}$")
FACTION_RE = re.compile(r"^[A-Za-z0-9_-]{1,16}$")
VERB_RE = re.compile(r"^[A-Za-z]+$")


class ParseError(ValueError):
    """A recoverable protocol error with a stable machine code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def decode_int(raw):
    """Decode a canonical signed decimal without accepting floats or plus signs."""
    if not raw or raw in ("-", "+") or len(raw) > 12:
        raise ParseError("ARG")
    start = 1 if raw[0] == "-" else 0
    if start == len(raw) or any(ch < "0" or ch > "9" for ch in raw[start:]):
        raise ParseError("ARG")
    return int(raw)


def tokenize(line):
    """Return (verb, pairs) after validating every key=value token."""
    text = line.strip()
    if len(text) > 512:
        raise ParseError("SYNTAX")
    words = text.split()
    if not words or "=" in words[0]:
        raise ParseError("SYNTAX")
    verb = words[0].upper()
    if not VERB_RE.match(verb):
        raise ParseError("SYNTAX")
    pairs = {}
    for word in words[1:]:
        if word.count("=") != 1:
            raise ParseError("SYNTAX")
        key, value = word.split("=")
        if not KEY_RE.match(key) or not value:
            raise ParseError("ARG")
        if key in pairs:
            raise ParseError("ARG")
        if len(pairs) >= 12:
            raise ParseError("ARG")
        pairs[key] = value
    return verb, pairs
