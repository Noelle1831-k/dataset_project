"""Indexed node/edge repository and graph aggregate helpers."""

from domain import Node, Edge
from lexer import CliError


class Registry:
    """In-memory repository keyed by node id and directed edge endpoints."""

    def __init__(self):
        self.nodes = {}
        self.edges = {}

    def add_node(self, node):
        """Insert a node, rejecting duplicate identifiers."""
        if node.ident in self.nodes:
            raise CliError("EXISTS")
        self.nodes[node.ident] = node

    def add_edge(self, edge):
        """Insert a directed edge after endpoint and duplicate checks."""
        if edge.key() in self.edges:
            raise CliError("EXISTS")
        if edge.src not in self.nodes or edge.dst not in self.nodes:
            raise CliError("NOT_FOUND")
        self.edges[edge.key()] = edge

    def remove_node(self, ident):
        """Remove a node and report how many incident edges were deleted."""
        if ident not in self.nodes:
            raise CliError("NOT_FOUND")
        del self.nodes[ident]
        doomed = [key for key in self.edges if key[0] == ident or key[1] == ident]
        for key in doomed:
            del self.edges[key]
        return len(doomed)

    def node_count(self):
        """Return the current number of nodes."""
        return len(self.nodes)

    def edge_count(self):
        """Return the current number of directed edges."""
        return len(self.edges)

    def incident_weights(self, ident):
        """Return incoming/outgoing degree counts and summed link weights."""
        incoming = 0
        outgoing = 0
        in_weight = 0
        out_weight = 0
        for edge in self.edges.values():
            if edge.dst == ident:
                incoming += 1
                in_weight += edge.weight
            if edge.src == ident:
                outgoing += 1
                out_weight += edge.weight
        return incoming, outgoing, in_weight, out_weight

    def influence(self, node):
        """Compute the deterministic weighted-degree influence score."""
        incoming, outgoing, in_weight, out_weight = self.incident_weights(node.ident)
        return node.weight * 2 + in_weight + out_weight, incoming, outgoing

    def clone(self):
        """Create an independent deep copy suitable for a journal snapshot."""
        copy = Registry()
        copy.nodes = {key: value.clone() for key, value in self.nodes.items()}
        copy.edges = {key: value.clone() for key, value in self.edges.items()}
        return copy

    def restore(self, snapshot):
        """Replace this repository's contents from a stored snapshot."""
        self.nodes = {key: value.clone() for key, value in snapshot.nodes.items()}
        self.edges = {key: value.clone() for key, value in snapshot.edges.items()}
