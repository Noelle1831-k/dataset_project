"""Core entities and graph invariants."""

from lexer import CliError, fail

KIND_MODULE = "module"
KIND_CLASS = "class"
KINDS = (KIND_MODULE, KIND_CLASS)
MIN_COMPLEXITY = 0
MAX_COMPLEXITY = 1000


class Node:
    """A dependency node with an ordered outgoing edge list."""

    __slots__ = ("ident", "kind", "complexity", "deps")

    def __init__(self, ident, kind, complexity, deps):
        self.ident = ident
        self.kind = kind
        self.complexity = complexity
        self.deps = list(deps)

    def clone(self):
        """Return an independent copy suitable for a snapshot."""
        return Node(self.ident, self.kind, self.complexity, self.deps)

    @property
    def dep_count(self):
        """Number of direct outgoing dependencies."""
        return len(self.deps)


def parse_kind(token):
    """Decode a node kind."""
    if token not in KINDS:
        fail("KIND", token)
    return token


def build_node(ident, kind, complexity, deps):
    """Create a node after enforcing identity and edge invariants."""
    if ident in deps:
        fail("SELF_DEP", ident)
    if len(set(deps)) != len(deps):
        fail("DUP_DEP", ident)
    return Node(ident, kind, complexity, deps)


def edge_total(nodes):
    """Count all directed edges in an iterable of nodes."""
    total = 0
    for node in nodes:
        total += node.dep_count
    return total


def node_line(node, impact):
    """Render one canonical node record."""
    return "NODE id={} kind={} complexity={} deps={} impact={}".format(
        node.ident, node.kind, node.complexity, node.dep_count, impact
    )


def clone_map(nodes):
    """Clone a mapping of nodes while preserving identity keys."""
    result = {}
    for ident, node in nodes.items():
        result[ident] = node.clone()
    return result
