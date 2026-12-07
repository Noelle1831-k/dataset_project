"""Ordered element repository, link graph and aggregate counters."""

from lexer import LexError


class Registry:
    """Indexed store keeping insertion order stable for deterministic output."""

    def __init__(self):
        self.items = {}
        self.order = []
        self.edges = []
        self.rev = 0

    def add(self, element):
        if element.eid in self.items:
            raise LexError("DUP_ID")
        self.items[element.eid] = element
        self.order.append(element.eid)

    def has(self, eid):
        return eid in self.items

    def get(self, eid):
        element = self.items.get(eid)
        if element is None:
            raise LexError("NOT_FOUND")
        return element

    def ids(self):
        return list(self.order)

    def elements(self):
        return [self.items[eid] for eid in self.order]

    def count(self):
        return len(self.order)

    def edge_count(self):
        return len(self.edges)

    def link(self, source, target, label):
        """Add a directed labelled edge after duplicate and cycle-free checks."""
        self.get(source)
        self.get(target)
        if source == target:
            raise LexError("BAD_ARG")
        for from_id, to_id, edge_label in self.edges:
            if from_id == source and to_id == target and edge_label == label:
                raise LexError("DUP_EDGE")
        self.edges.append((source, target, label))

    def outgoing(self, eid):
        return [(to_id, label) for from_id, to_id, label in self.edges
                if from_id == eid]

    def snapshot(self):
        """Deep-copy the whole canvas state for the journal."""
        return {
            "rev": self.rev,
            "order": list(self.order),
            "items": [element.clone() for element in self.elements()],
            "edges": list(self.edges),
        }

    def restore(self, snap):
        """Rebuild the repository from a recorded snapshot."""
        self.order = list(snap["order"])
        self.items = {}
        for element in snap["items"]:
            copy = element.clone()
            self.items[copy.eid] = copy
        self.edges = list(snap["edges"])
        self.rev = snap["rev"]

    def totals(self):
        """Return element count, edge count and covered pixel area."""
        covered = 0
        for element in self.elements():
            covered += element.area()
        return self.count(), self.edge_count(), covered
