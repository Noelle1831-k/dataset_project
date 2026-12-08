"""Indexed module repository with aggregate counters."""
from domain import Node, make_node, MAX_MODULES, MAX_EDGES


class Registry:
    """Holds module vertices plus their aggregate edge bookkeeping."""

    def __init__(self):
        self.nodes = {}
        self.edges = set()
        self.total_loc = 0

    def node_count(self):
        return len(self.nodes)

    def edge_count(self):
        return len(self.edges)

    def has(self, name):
        return name in self.nodes

    def get(self, name):
        return self.nodes.get(name)

    def is_empty(self):
        return len(self.nodes) == 0

    def add_node(self, name, loc):
        """Insert a fresh module; None signals a duplicate or budget stop."""
        if name in self.nodes:
            return None
        if len(self.nodes) >= MAX_MODULES:
            return None
        node = make_node(name, loc)
        if node is None:
            return None
        self.nodes[name] = node
        self.total_loc += loc
        return node

    def drop_node(self, name):
        """Remove a module and every incident edge, returning edge count lost."""
        node = self.nodes.get(name)
        if node is None:
            return -1
        lost = len(node.out_edges) + len(node.in_edges)
        for dst in list(node.out_edges):
            self.edges.discard((name, dst))
            other = self.nodes.get(dst)
            if other is not None:
                other.in_edges.discard(name)
        for src in list(node.in_edges):
            self.edges.discard((src, name))
            other = self.nodes.get(src)
            if other is not None:
                other.out_edges.discard(name)
        self.total_loc -= node.loc
        del self.nodes[name]
        return lost

    def add_edge(self, src, dst):
        """Insert a directed edge when both endpoints exist and it is new."""
        if src not in self.nodes or dst not in self.nodes:
            return False
        if src == dst or (src, dst) in self.edges:
            return False
        if len(self.edges) >= MAX_EDGES:
            return False
        self.nodes[src].out_edges.add(dst)
        self.nodes[dst].in_edges.add(src)
        self.edges.add((src, dst))
        return True

    def drop_edge(self, src, dst):
        """Delete an existing directed edge."""
        if (src, dst) not in self.edges:
            return False
        self.nodes[src].out_edges.discard(dst)
        self.nodes[dst].in_edges.discard(src)
        self.edges.discard((src, dst))
        return True

    def has_edge(self, src, dst):
        return (src, dst) in self.edges

    def successors(self, name):
        node = self.nodes.get(name)
        return [] if node is None else sorted(node.out_edges)

    def predecessors(self, name):
        node = self.nodes.get(name)
        return [] if node is None else sorted(node.in_edges)

    def roots(self):
        return sorted(n for n in self.nodes if not self.nodes[n].in_edges)

    def leaves(self):
        return sorted(n for n in self.nodes if not self.nodes[n].out_edges)

    def sorted_names(self):
        return sorted(self.nodes)

    def reset(self):
        self.nodes = {}
        self.edges = set()
        self.total_loc = 0

    def snapshot(self):
        """Immutable structural copy used by the journal."""
        copy = Registry()
        for name in sorted(self.nodes):
            node = self.nodes[name]
            copy.nodes[name] = Node(name, node.loc)
        for src, dst in sorted(self.edges):
            copy.nodes[src].out_edges.add(dst)
            copy.nodes[dst].in_edges.add(src)
            copy.edges.add((src, dst))
        copy.total_loc = self.total_loc
        return copy
