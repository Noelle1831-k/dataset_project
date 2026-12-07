"""Graph entities, colors, and construction invariants for NoteGraph."""

from dataclasses import dataclass
from lexer import CliError, is_identifier, is_label

COLORS = ("blue", "green", "red", "amber", "violet", "gray")
DEFAULT_COLOR = "blue"
DEFAULT_NODE_WEIGHT = 50
DEFAULT_LINK_WEIGHT = 10
MIN_WEIGHT = 0
MAX_WEIGHT = 100


@dataclass
class Node:
    """A mind-map concept and its presentation attributes."""

    ident: str
    label: str
    color: str
    weight: int

    def clone(self):
        """Return an independent node copy for journal snapshots."""
        return Node(self.ident, self.label, self.color, self.weight)


@dataclass
class Edge:
    """A directed, labeled relationship between two concepts."""

    src: str
    dst: str
    label: str
    weight: int

    def clone(self):
        """Return an independent edge copy for journal snapshots."""
        return Edge(self.src, self.dst, self.label, self.weight)

    def key(self):
        """Return the canonical uniqueness key for this directed link."""
        return self.src, self.dst


def make_node(ident, label, color=DEFAULT_COLOR, weight=DEFAULT_NODE_WEIGHT):
    """Build a node after validating identity, styling, and weight."""
    if not is_identifier(ident):
        raise CliError("BAD_ARG")
    if not is_label(label):
        raise CliError("BAD_ARG")
    if color not in COLORS:
        raise CliError("BAD_ARG")
    if weight < MIN_WEIGHT or weight > MAX_WEIGHT:
        raise CliError("BAD_ARG")
    return Node(ident, label, color, weight)


def make_edge(src, dst, label, weight=DEFAULT_LINK_WEIGHT):
    """Build a directed edge, rejecting self links and bad weights."""
    if not is_identifier(src) or not is_identifier(dst):
        raise CliError("BAD_ARG")
    if src == dst:
        raise CliError("BAD_ARG")
    if not is_label(label):
        raise CliError("BAD_ARG")
    if weight < MIN_WEIGHT or weight > MAX_WEIGHT:
        raise CliError("BAD_ARG")
    return Edge(src, dst, label, weight)


def update_node(node, label=None, color=None, weight=None):
    """Apply a partial update to an existing node in place."""
    if label is not None:
        if not is_label(label):
            raise CliError("BAD_ARG")
        node.label = label
    if color is not None:
        if color not in COLORS:
            raise CliError("BAD_ARG")
        node.color = color
    if weight is not None:
        if weight < MIN_WEIGHT or weight > MAX_WEIGHT:
            raise CliError("BAD_ARG")
        node.weight = weight
