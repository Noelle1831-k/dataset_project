"""Domain entities, edge constants and invariant checks."""

STATUS_OK = "OK"
STATUS_ERR = "ERR"

ERR_ARGS = "ARGS"
ERR_NOENT = "NOENT"
ERR_DUP = "DUP"
ERR_EDGE = "EDGE"
ERR_CYCLE = "CYCLE"
ERR_EMPTY = "EMPTY"
ERR_UNKNOWN = "UNKNOWN"

EDGE_FORWARD = 1
EDGE_REVERSE = -1

MAX_MODULES = 2000
MAX_EDGES = 20000


class Node:
    """A module vertex with a physical line count and adjacency sets."""

    __slots__ = ("name", "loc", "out_edges", "in_edges")

    def __init__(self, name, loc):
        self.name = name
        self.loc = loc
        self.out_edges = set()
        self.in_edges = set()

    def fan_out(self):
        return len(self.out_edges)

    def fan_in(self):
        return len(self.in_edges)

    def sorted_deps(self):
        return sorted(self.out_edges)

    def degree_total(self):
        return len(self.out_edges) + len(self.in_edges)


class Edge:
    """An immutable directed dependency relation."""

    __slots__ = ("src", "dst")

    def __init__(self, src, dst):
        self.src = src
        self.dst = dst

    def key(self):
        return (self.src, self.dst)

    def reversed(self):
        return Edge(self.dst, self.src)


def make_node(name, loc):
    """Build a node only when the loc invariant holds."""
    if loc < 0 or loc > 1000000:
        return None
    return Node(name, loc)


def make_edge(src, dst):
    """Build a directed edge; self edges are domain-invalid."""
    if src == dst:
        return None
    return Edge(src, dst)


def is_valid_transition(before, after):
    """Monotone node/edge budget guard for bulk admission."""
    if before < 0 or after < 0:
        return False
    return before <= after


def density_bp(nodes, edges):
    """Edge density in basis points, integer floor division."""
    if nodes <= 1:
        return 0
    denom = nodes * (nodes - 1)
    return (edges * 10000) // denom


def format_pair(src, dst):
    """Canonical dependency token used by report and error lines."""
    return "%s>%s" % (src, dst)
