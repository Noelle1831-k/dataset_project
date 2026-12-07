"""Line tokenizer and strict typed-value decoders for the CLI protocol."""

from dataclasses import dataclass, field

ERR_SYNTAX = "SYNTAX"
ERR_ARG = "ARG"


@dataclass
class Lexed:
    """A parsed command line, or a syntax error marker."""
    command: str
    values: dict = field(default_factory=dict)
    error: str | None = None


def parse_slug(text):
    """Return a valid 1..24 character lowercase skill slug, else None."""
    if not text or len(text) > 24:
        return None
    if text[0] < "a" or text[0] > "z":
        return None
    for ch in text:
        if not (ch.isdigit() or ("a" <= ch <= "z") or ch in "_-"):
            return None
    return text


def parse_int(text, low, high):
    """Strict non-negative decimal integer inside an inclusive range."""
    if not text:
        return None
    total = 0
    for ch in text:
        if ch < "0" or ch > "9":
            return None
        total = total * 10 + (ord(ch) - 48)
        if total > high:
            return None
    if total < low:
        return None
    return total


def parse_line(line):
    """Tokenize one input line; None means an ignorable blank line."""
    body = line.strip()
    if not body:
        return None
    parts = body.split()
    command = parts[0].upper()
    if not command.isalpha():
        return Lexed(command, {}, ERR_SYNTAX)
    values = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            return Lexed(command, {}, ERR_SYNTAX)
        key, value = token.split("=", 1)
        if not key or not value:
            return Lexed(command, {}, ERR_SYNTAX)
        key = key.lower()
        if not key.isalpha() and "_" not in key:
            return Lexed(command, {}, ERR_SYNTAX)
        if key in values:
            return Lexed(command, {}, ERR_ARG)
        values[key] = value
    return Lexed(command, values, None)


def check_keys(values, allowed):
    """True when every supplied key belongs to the command's allowed set."""
    for key in values:
        if key not in allowed:
            return False
    return True


def decode_skill(values, require_all=True):
    """Decode skill fields into a tuple, or return None on any invalid input."""
    allowed = {"skill", "attr", "complexity", "progression"}
    if not check_keys(values, allowed):
        return None
    if "skill" not in values:
        return None
    skill_id = parse_slug(values["skill"])
    if skill_id is None:
        return None
    attr = parse_int(values.get("attr", ""), 0, 100)
    complexity = parse_int(values.get("complexity", ""), 1, 10)
    progression = parse_int(values.get("progression", ""), 0, 100)
    if require_all and (attr is None or complexity is None or progression is None):
        return None
    if not require_all and all(v is None for v in (attr, complexity, progression)):
        return None
    return skill_id, attr, complexity, progression
