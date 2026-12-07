"""Indexed node repository and aggregate counters."""

from domain import clone_map, edge_total
from lexer import fail


class Registry:
    """Mutable graph store with a reverse dependency index."""

    def __init__(self):
        self.nodes = {}
        self.reverse = {}

    def exists(self, ident):
        """Check whether a node is registered."""
        return ident in self.nodes

    def get(self, ident):
        """Return a node or raise a stable not-found error."""
        node = self.nodes.get(ident)
        if node is None:
            fail("NOT_FOUND", ident)
        return node

    def add(self, node):
        """Insert one node and refresh indexes."""
        if node.ident in self.nodes:
            fail("DUPLICATE", node.ident)
        self.nodes[node.ident] = node
        self.rebuild_index()

    def replace(self, node):
        """Replace an existing node with a new immutable value."""
        if node.ident not in self.nodes:
            fail("NOT_FOUND", node.ident)
        self.nodes[node.ident] = node
        self.rebuild_index()

    def remove(self, ident):
        """Delete a registered node."""
        self.get(ident)
        del self.nodes[ident]
        self.rebuild_index()

    def rebuild_index(self):
        """Recompute direct dependents from outgoing edge lists."""
        self.reverse = {ident: [] for ident in self.nodes}
        for ident, node in self.nodes.items():
            for dep in node.deps:
                self.reverse[dep].append(ident)
        for values in self.reverse.values():
            values.sort()

    def direct_dependents(self, ident):
        """Return sorted direct reverse neighbors."""
        return list(self.reverse.get(ident, []))

    def all_nodes(self):
        """Return nodes ordered by ascending ID."""
        return [self.nodes[key] for key in sorted(self.nodes)]

    def count(self):
        """Number of registered nodes."""
        return len(self.nodes)

    def edges(self):
        """Total number of directed edges."""
        return edge_total(self.nodes.values())

    def snapshot(self):
        """Capture an independent deep copy for journal replay."""
        return clone_map(self.nodes)

    def restore(self, snapshot):
        """Replace current state with a previously captured snapshot."""
        self.nodes = clone_map(snapshot)
        self.rebuild_index()
