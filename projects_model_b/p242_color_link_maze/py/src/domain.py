"""Domain entities, color codes and invariants."""
from dataclasses import dataclass
from typing import Dict, Optional, Tuple

COLORS = ("RED", "BLUE", "GREEN", "YELLOW")
COLOR_ID = {name: i for i, name in enumerate(COLORS)}
MAX_DIM = 64
MAX_ID = 9999


@dataclass(frozen=True)
class Block:
    """An immutable colored block occupying one maze cell."""
    ident: int
    color: int
    row: int
    col: int


@dataclass(frozen=True)
class Link:
    """An undirected adjacency edge between two blocks."""
    left: int
    right: int
    color: int


def color_index(token: str) -> Optional[int]:
    """Resolve a canonical color name to its stable integer code."""
    return COLOR_ID.get(token.upper())


def color_name(index: int) -> str:
    """Render a color code for protocol output."""
    return COLORS[index] if 0 <= index < len(COLORS) else "?"


def make_block(ident: int, color: int, row: int, col: int) -> Block:
    """Build a validated domain block; callers validate ranges first."""
    return Block(ident, color, row, col)


def make_link(first: int, second: int, color: int) -> Link:
    """Build a normalised undirected link with ordered endpoints."""
    lo, hi = (first, second) if first < second else (second, first)
    return Link(lo, hi, color)


def adjacent(first: Block, second: Block) -> bool:
    """Return true when two cells share exactly one orthogonal edge."""
    return abs(first.row - second.row) + abs(first.col - second.col) == 1


def in_bounds(row: int, col: int, width: int, height: int) -> bool:
    """Check a cell against maze dimensions."""
    return 0 <= row < height and 0 <= col < width


def parse_color(token: str) -> Optional[int]:
    """Decode color case-insensitively, rejecting unknown names."""
    return color_index(token)


def block_key(block: Block) -> Tuple[int, int, int, int]:
    """Canonical filter/sort key for block listings."""
    return (block.color, block.row, block.col, block.ident)


def degree_map(blocks: Dict[int, Block], links: list) -> Dict[int, int]:
    """Accumulate undirected degree counts for every block."""
    degrees = {ident: 0 for ident in blocks}
    for link in links:
        if link.left in degrees:
            degrees[link.left] += 1
        if link.right in degrees:
            degrees[link.right] += 1
    return degrees
