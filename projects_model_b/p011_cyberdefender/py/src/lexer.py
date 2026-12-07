"""Line tokenizer and primitive field decoders."""
from typing import Dict, Iterable, List, Set

class LexError(Exception):
    """Protocol error carrying a stable output code."""
    def __init__(self, code: str) -> None:
        super().__init__(code)
        self.code = code

def tokenize(line: str) -> List[str]:
    """Split one input line and enforce a small token budget."""
    text = line.strip()
    if not text:
        return []
    tokens = text.split()
    if len(tokens) > 64:
        raise LexError("SYNTAX")
    return tokens

def parse_uint(token: str, low: int, high: int) -> int:
    """Decode a bounded non-negative decimal integer."""
    if not token or not token.isdigit():
        raise LexError("ARG")
    value = int(token)
    if value < low or value > high:
        raise LexError("ARG")
    return value

def parse_id(token: str) -> str:
    """Validate a compact ASCII identifier."""
    if not 1 <= len(token) <= 15:
        raise LexError("ARG")
    for ch in token:
        if not (("A" <= ch <= "Z") or ("a" <= ch <= "z") or ("0" <= ch <= "9") or ch in "_-"):
            raise LexError("ARG")
    return token

def parse_source(token: str) -> str:
    """Validate an event-source token."""
    if not 1 <= len(token) <= 31:
        raise LexError("ARG")
    for ch in token:
        if not (("A" <= ch <= "Z") or ("a" <= ch <= "z") or ("0" <= ch <= "9") or ch in "_-"):
            raise LexError("ARG")
    return token

def parse_pairs(tokens: Iterable[str], allowed: Set[str]) -> Dict[str, str]:
    """Decode exactly one key=value mapping per token."""
    result: Dict[str, str] = {}
    for token in tokens:
        parts = token.split("=")
        if len(parts) != 2 or not parts[0] or not parts[1]:
            raise LexError("SYNTAX")
        key, value = parts
        if key not in allowed:
            raise LexError("SYNTAX")
        if key in result:
            raise LexError("DUPLICATE")
        result[key] = value
    return result

def require_fields(pairs: Dict[str, str], names: Iterable[str]) -> None:
    """Reject a mapping missing any required field."""
    for name in names:
        if name not in pairs:
            raise LexError("ARG")
