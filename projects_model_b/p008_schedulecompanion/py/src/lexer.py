"""Line tokenizer and typed decoders for the ScheduleCompanion protocol."""
from dataclasses import dataclass

WORD_LIMIT = 16


@dataclass(frozen=True)
class Decoded:
    """Result of a token decode: either a value or an error detail."""

    value: object
    error: str

    def ok(self):
        return self.error == ""


def split_tokens(line):
    """Split a raw input line into whitespace separated tokens."""
    return line.strip().split()


def split_command(tokens):
    """Return (uppercased command, argument tokens) for a token list."""
    if not tokens:
        return "", []
    return tokens[0].upper(), tokens[1:]


def parse_int(raw, lo, hi, name):
    """Decode a strict unsigned decimal integer inside an inclusive range."""
    guard = raw is not None and raw.isdigit() and raw.isascii()
    if not guard:
        return Decoded(None, "int " + name)
    value = int(raw)
    if value < lo or value > hi:
        return Decoded(None, "range " + name)
    return Decoded(value, "")


def parse_word(raw, name, limit=WORD_LIMIT):
    """Decode an alphanumeric identifier/word with a fixed length limit."""
    if raw is None or len(raw) < 1 or len(raw) > limit:
        return Decoded(None, "word " + name)
    for char in raw:
        if not (char.isascii() and char.isalnum()):
            return Decoded(None, "word " + name)
    return Decoded(raw, "")


def parse_pairs(tokens, allowed):
    """Decode `key=value` tokens into a dict, rejecting unknown/duplicate keys."""
    values = {}
    for token in tokens:
        if "=" not in token:
            return None, "syntax token=" + token
        key, _, raw = token.partition("=")
        if key not in allowed:
            return None, "key " + key
        if key in values:
            return None, "dup " + key
        values[key] = raw
    return values, ""


def require_pairs(values, keys):
    """Ensure every required key is present, returning an error detail or ''."""
    for key in keys:
        if key not in values:
            return "missing " + key
    return ""


def singleton(tokens, name):
    """Decode a single positional integer argument, e.g. `PLAN 120`."""
    if len(tokens) != 1:
        return Decoded(None, "argc " + name)
    return parse_int(tokens[0], 0, 1 << 31, name)
