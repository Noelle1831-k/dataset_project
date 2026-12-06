"""Line tokenizer with strict integer and identifier validation helpers."""

from typing import List, Optional

ID_MAX = 12
INT_MAX_LEN = 6


def tokenize(line: str) -> List[str]:
    return line.strip().split()


def valid_id(text: str) -> bool:
    if not text or len(text) > ID_MAX:
        return False
    first = text[0]
    if not (first.isascii() and first.isalpha()):
        return False
    i = 1
    while i < len(text):
        ch = text[i]
        if ch.isascii() and (ch.isalnum() or ch == "_"):
            i += 1
            continue
        return False
    return True


def to_int(text: str) -> Optional[int]:
    if not text or len(text) > INT_MAX_LEN:
        return None
    start = 1 if text[0] == "-" else 0
    if start == len(text):
        return None
    i = start
    while i < len(text):
        if not (text[i].isascii() and text[i].isdigit()):
            return None
        i += 1
    return int(text)


def in_range(value: int, lo: int, hi: int) -> bool:
    return lo <= value <= hi


def argc_is(tokens: List[str], allowed) -> bool:
    return len(tokens) in allowed


def command_of(tokens: List[str]) -> str:
    return tokens[0].upper()
