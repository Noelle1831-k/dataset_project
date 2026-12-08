"""Domain entities, limits and invariant checks for duplication analysis."""

from dataclasses import dataclass

MIN_BLOCK = 2
DEFAULT_MIN_BLOCK = 3
MAX_MIN_BLOCK = 32
MAX_TOKENS = 64
MAX_FILES = 40
MAX_BLOCK_RECORDS = 4096
MAX_HISTORY = 256
MAX_TOKEN_POOL = 2048
NAME_WIDTH = 32


@dataclass
class SourceFile:
    """One registered file reduced to a normalized token stream."""

    name: str
    token_ids: list

    def token_count(self):
        return len(self.token_ids)

    def copy_ids(self):
        return list(self.token_ids)


@dataclass
class DuplicateBlock:
    """A maximal shared token run between two distinct files."""

    length: int
    a_name: str
    a_line: int
    b_name: str
    b_line: int
    first_token: str

    def sort_key(self):
        """Multi-key order: longest first, then both locations ascending."""
        return (-self.length, self.a_name, self.a_line, self.b_name, self.b_line)

    def render(self):
        return "BLOCK len={} a={}:{} b={}:{} first={}".format(
            self.length, self.a_name, self.a_line, self.b_name, self.b_line,
            self.first_token)


def make_source_file(name, token_ids):
    """Build a file entry after checking domain invariants."""
    if not 1 <= len(token_ids) <= MAX_TOKENS:
        raise ValueError("token count out of range")
    return SourceFile(name, list(token_ids))


def bounded_block_size(value):
    """Clamp a candidate block size to the supported inclusive range."""
    if value < MIN_BLOCK:
        return MIN_BLOCK
    if value > MAX_MIN_BLOCK:
        return MAX_MIN_BLOCK
    return value
