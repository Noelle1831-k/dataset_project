"""Line tokenization and bounded integer decoding."""
from typing import List, Optional

COLORS = ("RED", "BLUE", "GREEN", "YELLOW")
MAX_DIM = 64
MAX_ID = 9999
MAX_TOP = 64


def tokenize(line: str) -> List[str]:
    """Split a protocol line into whitespace-delimited tokens."""
    return line.strip().split()


def lex_int(tok: str, lo: int, hi: int) -> Optional[int]:
    """Decode a plain base-10 integer and enforce a closed range."""
    if not tok:
        return None
    body = tok[1:] if tok.startswith("-") else tok
    if not body or len(body) > 10 or not body.isascii() or not body.isdigit():
        return None
    value = int(tok)
    if value < lo or value > hi:
        return None
    return value


def lex_pos(tok: str) -> Optional[int]:
    """Decode a non-negative cell coordinate."""
    return lex_int(tok, 0, MAX_DIM - 1)


def lex_id(tok: str) -> Optional[int]:
    """Decode a positive block identifier."""
    return lex_int(tok, 1, MAX_ID)


def command_of(tokens: List[str]) -> str:
    """Return the upper-case command token, or the empty string."""
    return tokens[0].upper() if tokens else ""
