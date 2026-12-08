"""Line tokenizer and strict scalar decoders."""
from typing import List, Optional, Tuple

COMMANDS = ("DEFINE", "UPDATE", "REMOVE", "ROLLBACK", "FILTER", "LEADERBOARD", "REPORT")
ROLES = ("primary", "accent", "neutral", "background", "text")
HEX_DIGITS = "0123456789ABCDEF"


def split_tokens(line: str) -> List[str]:
    """Trim a protocol line and split it on arbitrary whitespace."""
    text = line.strip()
    if not text or text.startswith("#"):
        return []
    return text.split()


def decode_int(token: str, low: int, high: int) -> Optional[int]:
    """Decode a signed base-10 integer inside an inclusive range."""
    if not token:
        return None
    body = token[1:] if token[0] in "+-" else token
    if not body or not body.isdigit():
        return None
    value = int(token)
    if value < low or value > high:
        return None
    return value


def decode_id(token: str) -> Optional[str]:
    """Accept canonical lowercase palette identifiers only."""
    if not 1 <= len(token) <= 12:
        return None
    for char in token:
        if not (char.isdigit() or ("a" <= char <= "z") or char == "_"):
            return None
    return token


def decode_hex(token: str) -> Optional[str]:
    """Normalize #RRGGBB or RRGGBB to uppercase canonical form."""
    body = token[1:] if token.startswith("#") else token
    if len(body) != 6:
        return None
    for char in body.upper():
        if char not in HEX_DIGITS:
            return None
    return "#" + body.upper()


def decode_role(token: str) -> Optional[str]:
    """Map a case-insensitive role token to its canonical lowercase form."""
    role = token.lower()
    return role if role in ROLES else None


def check_arity(command: str, count: int) -> bool:
    """Validate argument counts for the fixed command grammar."""
    if command in ("DEFINE", "FILTER"):
        return count == 3
    if command == "UPDATE":
        return count in (2, 3)
    if command in ("REMOVE", "ROLLBACK", "LEADERBOARD"):
        return count == 1
    if command in ("REPORT", "EXIT", "QUIT"):
        return count == 0
    return False


def classify(tokens: List[str]) -> Tuple[Optional[str], List[str]]:
    """Return an uppercase command and arguments, or an unknown command."""
    if not tokens:
        return None, []
    command = tokens[0].upper()
    if command in COMMANDS or command in ("EXIT", "QUIT"):
        return command, tokens[1:]
    return command, tokens[1:]
