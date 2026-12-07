"""Predicate filtering, ordered scans and color leaderboards."""
from typing import List, Optional

from domain import block_key, color_name
from registry import Registry


def filter_blocks(registry: Registry, color: Optional[int] = None) -> List[dict]:
    """Return block rows matching an optional color predicate."""
    rows = []
    for block in sorted(registry.blocks.values(), key=block_key):
        if color is not None and block.color != color:
            continue
        rows.append({"id": block.ident, "color": color_name(block.color),
                     "row": block.row, "col": block.col})
    return rows


def scan_links(registry: Registry) -> List[dict]:
    """Return links ordered by endpoint pair."""
    rows = []
    for link in sorted(registry.links, key=lambda item: (item.left, item.right)):
        rows.append({"a": link.left, "b": link.right,
                     "color": color_name(link.color)})
    return rows


def leaderboard(registry: Registry, limit: int) -> List[dict]:
    """Rank colors by link count, color score and name; return top K."""
    counts = registry.color_counts()
    links = {}
    for link in registry.links:
        links[link.color] = links.get(link.color, 0) + 1
    records = []
    for code, block_count in counts.items():
        link_count = links.get(code, 0)
        records.append({"color": color_name(code), "links": link_count,
                        "score": link_count * 10 + block_count * 5})
    records.sort(key=lambda row: (-row["links"], -row["score"], row["color"]))
    return records[:limit]
