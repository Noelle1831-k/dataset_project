"""Indexed in-memory repository for skill nodes and aggregate counters."""

from domain import (
    STATUS_AVAILABLE,
    STATUS_LEARNED,
    STATUS_LOCKED,
    STATUS_MAXED,
    score_of,
    status_of,
)


class Registry:
    """Owns node storage; insertion order is preserved by dict semantics."""

    def __init__(self):
        self.nodes = {}

    def reset(self):
        """Discard every registered definition."""
        self.nodes = {}

    def add(self, node):
        """Insert a node that the operation layer has already validated."""
        self.nodes[node.skill_id] = node

    def find(self, skill_id):
        """Return a node or None without raising."""
        return self.nodes.get(skill_id)

    def all_nodes(self):
        """Return nodes ordered by tier and identifier."""
        return sorted(self.nodes.values(), key=lambda n: (n.tier, n.skill_id))

    def total_nodes(self):
        return len(self.nodes)

    def spent_points(self):
        total = 0
        for node in self.nodes.values():
            total += node.ranks * node.cost
        return total

    def status_counts(self):
        counts = {
            STATUS_MAXED: 0,
            STATUS_LEARNED: 0,
            STATUS_LOCKED: 0,
            STATUS_AVAILABLE: 0,
        }
        for node in self.nodes.values():
            prereq = self.find(node.prereq) if node.prereq is not None else None
            counts[status_of(node, prereq)] += 1
        return counts

    def dump(self):
        """Create a compact immutable snapshot of definitions and ranks."""
        rows = []
        for node in self.nodes.values():
            rows.append(
                (node.skill_id, node.tier, node.cost, node.max_rank, node.prereq, node.ranks)
            )
        return tuple(rows)

    def load(self, rows):
        """Restore a snapshot produced by dump()."""
        self.nodes = {}
        for skill_id, tier, cost, max_rank, prereq, ranks in rows:
            from domain import SkillNode

            self.nodes[skill_id] = SkillNode(skill_id, tier, cost, max_rank, prereq, ranks)
