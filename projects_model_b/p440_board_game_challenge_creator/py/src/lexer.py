"""Line tokenizer plus typed scalar decoders shared by every operation."""
from dataclasses import dataclass, field


@dataclass
class Line:
    """A decoded input line: command plus unique key=value fields."""
    ok: bool
    code: str
    cmd: str = ""
    pairs: dict = field(default_factory=dict)


def _is_letter_key(text):
    """Keys are lowercase ASCII letters with optional underscores."""
    if not text:
        return False
    for ch in text:
        if not ("a" <= ch <= "z" or ch == "_"):
            return False
    return True


def _is_int_literal(text):
    """Accept only canonical decimal literals, optionally negative."""
    digits = text[1:] if text.startswith("-") else text
    if not digits:
        return False
    for ch in digits:
        if not ("0" <= ch <= "9"):
            return False
    return True


def tokenize(raw):
    """Split one raw line into a Line, rejecting malformed tokens."""
    text = raw.strip()
    if not text:
        return Line(False, "EMPTY")
    parts = text.split()
    cmd = parts[0]
    if not cmd.isalpha() or not cmd.isupper():
        return Line(False, "SYNTAX")
    pairs = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            return Line(False, "SYNTAX")
        key, value = token.split("=")
        if not _is_letter_key(key) or not value:
            return Line(False, "SYNTAX")
        if key in pairs:
            return Line(False, "SYNTAX")
        pairs[key] = value
    return Line(True, "", cmd, pairs)


def int_field(pairs, key, low, high, required=True):
    """Decode a bounded integer; returns (value, error-code)."""
    if key not in pairs:
        return None, ("ARG" if required else "")
    raw = pairs[key]
    if not _is_int_literal(raw):
        return None, "ARG"
    value = int(raw, 10)
    if value < low or value > high:
        return None, "RANGE"
    return value, ""


def word_field(pairs, key, allowed, required=True):
    """Decode one token constrained to an explicit allowed set."""
    if key not in pairs:
        return None, ("ARG" if required else "")
    value = pairs[key]
    if value not in allowed:
        return None, "ARG"
    return value, ""


def no_extra_keys(pairs, allowed):
    """True when every supplied key belongs to the command's schema."""
    for key in pairs:
        if key not in allowed:
            return False
    return True


def pattern_id(text, max_len):
    """Check a lowercase canonical identifier of bounded length."""
    if len(text) > max_len or not text:
        return False
    if not ("a" <= text[0] <= "z"):
        return False
    for ch in text[1:]:
        if not ("a" <= ch <= "z" or "0" <= ch <= "9" or ch == "_"):
            return False
    return True
