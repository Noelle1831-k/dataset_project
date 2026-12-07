"""Line-protocol tokenizer and strict scalar validators for the conquest CLI."""
from dataclasses import dataclass, field

MAX_LINE = 512
VERBS = {"INIT", "REGISTER", "ACT", "ROLLBACK", "FILTER", "REPORT", "EXIT", "QUIT"}


@dataclass
class Request:
    """Decoded verb plus raw key=value fields, or a syntax error."""
    verb: str
    pairs: dict[str, str] = field(default_factory=dict)
    error: str | None = None


def parse_request(line: str) -> Request:
    """Split one input line and reject malformed verbs or duplicate fields."""
    text = line.strip()
    if not text:
        return Request("")
    if len(text) > MAX_LINE:
        return Request("", {}, "ERR SYNTAX")
    parts = text.split()
    verb = parts[0].upper()
    if verb not in VERBS:
        return Request(verb, {}, "ERR CMD")
    pairs: dict[str, str] = {}
    for chunk in parts[1:]:
        if "=" not in chunk:
            return Request(verb, {}, "ERR SYNTAX")
        key, value = chunk.split("=", 1)
        if not key or not value or key in pairs:
            return Request(verb, {}, "ERR SYNTAX")
        pairs[key] = value
    return Request(verb, pairs, None)


def parse_integer(raw: str | None, low: int, high: int) -> tuple[int | None, str | None]:
    """Decode an inclusive bounded integer without accepting float notation."""
    if raw is None or raw == "":
        return None, "ERR ARG"
    body = raw[1:] if raw[0] in "+-" else raw
    if not body.isdigit():
        return None, "ERR ARG"
    try:
        value = int(raw, 10)
    except ValueError:
        return None, "ERR ARG"
    if value < low or value > high:
        return None, "ERR BOUNDS"
    return value, None


def parse_identifier(raw: str | None) -> tuple[str | None, str | None]:
    """Validate short ASCII identifiers used for armies and owners."""
    if raw is None or not 1 <= len(raw) <= 12:
        return None, "ERR ARG"
    for char in raw:
        if not (char.isalnum() or char == "_"):
            return None, "ERR ARG"
    return raw, None


def unknown_keys(pairs: dict[str, str], allowed: set[str]) -> bool:
    """Return true when the request contains a field outside its command grammar."""
    return any(key not in allowed for key in pairs)


def missing_keys(pairs: dict[str, str], required: set[str]) -> bool:
    """Return true when a mandatory field is absent."""
    return any(key not in pairs for key in required)
