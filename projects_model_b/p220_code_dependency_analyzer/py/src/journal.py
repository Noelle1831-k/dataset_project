"""Mutation history log with snapshot capture and rollback replay."""
from registry import Registry
from domain import Node

MAX_HISTORY = 4096


class Snapshot:
    """A flat copy of the graph at one point in time."""

    __slots__ = ("nodes", "edges", "label")

    def __init__(self, label):
        self.label = label
        self.nodes = {}
        self.edges = []

    def is_consistent(self):
        """Every recorded edge must reference a recorded node pair."""
        if not self.nodes:
            return not self.edges
        for src, dst in self.edges:
            if src not in self.nodes or dst not in self.nodes:
                return False
        return True

    def node_total(self):
        return len(self.nodes)

    def edge_total(self):
        return len(self.edges)


class JournalLog:
    """Bounded undo stack keyed by the mutating command name."""

    def __init__(self, limit=MAX_HISTORY):
        self.limit = limit
        self.frames = []
        self.applied = 0

    def depth(self):
        return len(self.frames)

    def capture(self, registry, label):
        """Build a pre-mutation snapshot without touching the undo stack."""
        snap = Snapshot(label)
        for name, node in registry.nodes.items():
            snap.nodes[name] = node.loc
        for src, dst in registry.edges:
            snap.edges.append((src, dst))
        return snap

    def push(self, snap):
        """Commit a snapshot onto the bounded undo stack."""
        if len(self.frames) >= self.limit:
            self.frames.pop(0)
        self.frames.append(snap)
        return snap

    def record(self, label, registry):
        """Capture and commit a snapshot in one step."""
        return self.push(self.capture(registry, label))

    def restore(self, registry, snap):
        """Rebuild the registry in place from a snapshot."""
        registry.reset()
        for name in sorted(snap.nodes):
            loc = snap.nodes[name]
            registry.nodes[name] = Node(name, loc)
            registry.total_loc += loc
        for src, dst in snap.edges:
            registry.nodes[src].out_edges.add(dst)
            registry.nodes[dst].in_edges.add(src)
            registry.edges.add((src, dst))

    def rollback(self, registry, steps):
        """Undo up to `steps` recorded mutations; returns count applied."""
        done = 0
        while done < steps and self.frames:
            snap = self.frames.pop()
            self.restore(registry, snap)
            done += 1
        self.applied += done
        return done

    def last_label(self):
        return self.frames[-1].label if self.frames else "-"

    def clear(self):
        self.frames = []
