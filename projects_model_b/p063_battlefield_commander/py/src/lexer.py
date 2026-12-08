"""Line tokenizer plus strict integer and identifier decoding."""

from typing import Any, Dict, Optional, Tuple

MAX_ID_LEN = 8
MAX_CMD_LEN = 12
INT64_MIN = -(2 ** 63)
INT64_MAX = 2 ** 63 - 1


def parse_int(text: str) -> Optional[int]:
    """Decode a signed base-10 integer without relying on host parsing quirks."""
    if not text:
        return None
    pos = 0
    sign = 1
    if text[0] == "-":
        sign = -1
        pos = 1
    elif text[0] == "+":
        return None
    if pos >= len(text):
        return None
    for ch in text[pos:]:
        if ch < "0" or ch > "9":
            return None
    value = sign * int(text[pos:])
    if value < INT64_MIN or value > INT64_MAX:
        return None
    return value


def in_range(value: Optional[int], low: int, high: int) -> bool:
    """Check a decoded integer against an inclusive interval."""
    return value is not None and low <= value <= high


def valid_id(text: str) -> bool:
    """Accept compact lowercase identifiers used by squad rosters."""
    if len(text) < 1 or len(text) > MAX_ID_LEN:
        return False
    for ch in text:
        if not ("a" <= ch <= "z" or "0" <= ch <= "9" or ch in "_-"):
            return False
    return True


def lex_line(line: str) -> Dict[str, Any]:
    """Split one protocol line into an uppercase verb and ordered key=value args."""
    parts = line.strip().split()
    if not parts:
        return {"ok": False, "code": "SYNTAX", "cmd": "", "args": {}}
    cmd = parts[0].upper()
    if len(cmd) > MAX_CMD_LEN or not all("A" <= ch <= "Z" for ch in cmd):
        return {"ok": False, "code": "SYNTAX", "cmd": "", "args": {}}
    args: Dict[str, str] = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            return {"ok": False, "code": "SYNTAX", "cmd": cmd, "args": {}}
        key, value = token.split("=", 1)
        if not key or not value or len(key) > 24:
            return {"ok": False, "code": "SYNTAX", "cmd": cmd, "args": {}}
        if key in args:
            return {"ok": False, "code": "ARG", "cmd": cmd, "args": {}}
        args[key] = value
    return {"ok": True, "code": "", "cmd": cmd, "args": args}


def exact_keys(args: Dict[str, str], required: Tuple[str, ...], optional: Tuple[str, ...] = ()) -> bool:
    """Require every mandatory key and reject extras."""
    keys = set(args)
    if not set(required).issubset(keys):
        return False
    return keys.issubset(set(required) | set(optional))
