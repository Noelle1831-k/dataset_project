"""Indexed block/link repository and aggregate queries."""
from typing import Dict, List, Optional, Tuple

from domain import Block, Link, degree_map


class Registry:
    """Stateful maze registry with id and cell indexes."""

    def __init__(self, width: int = 0, height: int = 0) -> None:
        self.width = width
        self.height = height
        self.blocks: Dict[int, Block] = {}
        self.links: List[Link] = []

    def reset(self, width: int, height: int) -> None:
        """Replace all state with an empty maze."""
        self.width, self.height = width, height
        self.blocks, self.links = {}, []

    def occupied(self, row: int, col: int) -> bool:
        """Check whether a cell already contains a block."""
        return any(b.row == row and b.col == col for b in self.blocks.values())

    def add_block(self, block: Block) -> None:
        """Insert a block; validation belongs to the operation layer."""
        self.blocks[block.ident] = block

    def find(self, ident: int) -> Optional[Block]:
        """Look up a block by identifier."""
        return self.blocks.get(ident)

    def has_link(self, left: int, right: int) -> bool:
        """Check an unordered endpoint pair."""
        return any(link.left == left and link.right == right for link in self.links)

    def add_link(self, link: Link) -> None:
        """Append a validated adjacency edge."""
        self.links.append(link)

    def color_counts(self) -> Dict[int, int]:
        """Count blocks per color code."""
        counts: Dict[int, int] = {}
        for block in self.blocks.values():
            counts[block.color] = counts.get(block.color, 0) + 1
        return counts

    def components(self) -> List[dict]:
        """Return deterministic same-color connected components."""
        adjacency: Dict[int, List[int]] = {ident: [] for ident in self.blocks}
        for link in self.links:
            adjacency[link.left].append(link.right)
            adjacency[link.right].append(link.left)
        seen, groups = set(), []
        for ident in sorted(self.blocks):
            if ident in seen:
                continue
            stack, members = [ident], []
            seen.add(ident)
            while stack:
                cur = stack.pop()
                members.append(cur)
                for nxt in sorted(adjacency[cur]):
                    if nxt not in seen:
                        seen.add(nxt)
                        stack.append(nxt)
            color = self.blocks[ident].color
            groups.append({"color": color, "members": members})
        return groups

    def degrees(self) -> Dict[int, int]:
        """Expose degree counts derived from live links."""
        return degree_map(self.blocks, self.links)

    def snapshot(self) -> Tuple[int, int, Dict[int, Block], List[Link]]:
        """Capture immutable-ish state for journal rollback."""
        return (self.width, self.height, dict(self.blocks), list(self.links))

    def restore(self, snap: Tuple[int, int, Dict[int, Block], List[Link]]) -> None:
        """Restore a snapshot captured by this registry."""
        self.width, self.height, blocks, links = snap
        self.blocks, self.links = dict(blocks), list(links)
