"""Stateful dependency operations and policy rules."""
from domain import (
    ERR_DUP, ERR_NOENT, ERR_EDGE, ERR_CYCLE, ERR_EMPTY,
    density_bp, format_pair,
)
from registry import Registry
from lexer import TokenError


class OperationEngine:
    """Applies graph mutations, enforcing acyclicity at every insertion."""

    def __init__(self, registry):
        self.reg = registry
        self.rejected_edges = 0
        self.accepted_edges = 0
        self.cycle_attempts = 0

    def register(self, name, loc):
        """Create a module node; duplicates are reported, never overwritten."""
        node = self.reg.add_node(name, loc)
        if node is None:
            return ("ERR", ERR_DUP, "REGISTER", name)
        return ("OK", "REGISTERED", name, str(loc))

    def reachable(self, start, goal):
        """Breadth-first reachability test used for cycle screening."""
        if start == goal:
            return True
        seen = set([start])
        queue = [start]
        head = 0
        while head < len(queue):
            cur = queue[head]
            head += 1
            node = self.reg.get(cur)
            if node is None:
                continue
            for nxt in sorted(node.out_edges):
                if nxt == goal:
                    return True
                if nxt not in seen:
                    seen.add(nxt)
                    queue.append(nxt)
        return False

    def depend(self, src, dst):
        """Add a dependency edge, rejecting cycles and duplicates."""
        if not self.reg.has(src) or not self.reg.has(dst):
            return ("ERR", ERR_NOENT, "DEPEND", src, dst)
        if src == dst:
            self.rejected_edges += 1
            return ("ERR", ERR_EDGE, "DEPEND", src, dst)
        if self.reg.has_edge(src, dst):
            self.rejected_edges += 1
            return ("ERR", ERR_EDGE, "DEPEND", src, dst)
        if self.reachable(dst, src):
            self.rejected_edges += 1
            self.cycle_attempts += 1
            return ("ERR", ERR_CYCLE, "DEPEND", src, dst)
        self.reg.add_edge(src, dst)
        self.accepted_edges += 1
        return ("OK", "DEPEND", src, dst, str(self.reg.edge_count()))

    def undepend(self, src, dst):
        """Remove one dependency edge."""
        if not self.reg.has(src) or not self.reg.has(dst):
            return ("ERR", ERR_NOENT, "UNDEPEND", src, dst)
        if not self.reg.drop_edge(src, dst):
            return ("ERR", ERR_NOENT, "UNDEPEND", src, dst)
        return ("OK", "UNDEPEND", src, dst, str(self.reg.edge_count()))

    def remove(self, name):
        """Delete a module together with all incident edges."""
        if not self.reg.has(name):
            return ("ERR", ERR_NOENT, "REMOVE", name)
        lost = self.reg.drop_node(name)
        return ("OK", "REMOVE", name, str(lost), str(self.reg.node_count()))

    def analyze(self):
        """Build the aggregate graph report lines."""
        if self.reg.is_empty():
            return ("ERR", ERR_EMPTY, "ANALYZE")
        nodes = self.reg.node_count()
        edges = self.reg.edge_count()
        roots = len(self.reg.roots())
        leaves = len(self.reg.leaves())
        head = "ANALYZE nodes=%d edges=%d cycles=0 roots=%d leaves=%d density=%d" % (
            nodes, edges, roots, leaves, density_bp(nodes, edges))
        lines = [head]
        for src, dst in sorted(self.reg.edges):
            lines.append("EDGE " + format_pair(src, dst))
        return ("OK", lines)
