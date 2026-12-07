"""Line tokenizer and primitive validators."""
from typing import List, Optional


def tokenize(line: str) -> List[str]:
    """Split a raw input line into whitespace-delimited tokens."""
    return line.strip().split()


def parse_size(token: str) -> Optional[int]:
    """Decode a bounded non-negative base-10 size."""
    if not token or not token.isdigit():
        return None
    value = int(token)
    if value > 10 ** 15:
        return None
    return value


def parse_kind(token: str) -> Optional[str]:
    """Normalize and validate a supported entry kind."""
    kind = token.upper()
    if kind in ("FILE", "DIR"):
        return kind
    return None


def valid_path(token: str) -> bool:
    """Accept a short, non-empty printable path token."""
    if not token or len(token) > 120:
        return False
    for ch in token:
        if ord(ch) < 33 or ord(ch) > 126:
            return False
    return True
