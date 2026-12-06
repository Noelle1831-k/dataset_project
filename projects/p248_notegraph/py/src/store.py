"""Core graph containers, adjacency indexing and node ordering."""


class Graph:
    """Directed labelled multigraph restricted to one edge per (src, dst) pair."""

    def __init__(self):
        self.nodes = {}
        self.edges = {}
        self.out = {}
        self.indeg = {}

    def add_node(self, node_id, title, color, weight):
        self.nodes[node_id] = {
            "id": node_id,
            "title": title,
            "color": color,
            "weight": weight,
        }
        self.out[node_id] = []
        self.indeg[node_id] = 0

    def add_edge(self, src, dst, label, weight):
        self.edges[(src, dst)] = {"src": src, "dst": dst, "label": label, "weight": weight}
        self.out[src].append(dst)
        self.out[src].sort()
        self.indeg[dst] += 1

    def remove_edge(self, src, dst):
        if (src, dst) not in self.edges:
            return False
        del self.edges[(src, dst)]
        self.out[src].remove(dst)
        self.indeg[dst] -= 1
        return True

    def incident_edges(self, node_id):
        """Every edge key touching node_id, captured before any deletion."""
        found = []
        for key in sorted(self.edges):
            if key[0] == node_id or key[1] == node_id:
                found.append(key)
        return found

    def node_ids(self):
        return sorted(self.nodes)

    def edge_keys(self):
        return sorted(self.edges)

    def has_node(self, node_id):
        return node_id in self.nodes

    def has_edge(self, src, dst):
        return (src, dst) in self.edges

    def degree(self, node_id):
        return len(self.out[node_id]) + self.indeg[node_id]
