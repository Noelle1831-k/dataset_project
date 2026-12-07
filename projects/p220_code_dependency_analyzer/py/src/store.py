"""Entity containers, adjacency lookup and capacity guards for the graph."""

MAX_NODES = 2048
MAX_EDGES = 8192


class Node:
    __slots__ = ("id", "name", "kind", "loc")

    def __init__(self, nid, name, kind, loc):
        self.id = nid
        self.name = name
        self.kind = kind
        self.loc = loc


class Store:
    def __init__(self):
        self.nodes = []
        self.edges = []

    def node_count(self):
        return len(self.nodes)

    def edge_count(self):
        return len(self.edges)

    def find(self, nid):
        index = 0
        while index < len(self.nodes):
            if self.nodes[index].id == nid:
                return index
            index += 1
        return -1

    def has_node(self, nid):
        return self.find(nid) >= 0

    def get(self, nid):
        index = self.find(nid)
        if index < 0:
            return None
        return self.nodes[index]

    def add_node(self, node):
        if len(self.nodes) >= MAX_NODES:
            return False
        if self.has_node(node.id):
            return False
        self.nodes.append(node)
        return True

    def restore_node(self, node):
        if self.has_node(node.id) or len(self.nodes) >= MAX_NODES:
            return False
        self.nodes.append(node)
        return True

    def drop_node(self, nid):
        index = self.find(nid)
        if index < 0:
            return None
        removed = self.nodes[index]
        del self.nodes[index]
        return removed

    def has_edge(self, src, dst):
        for edge in self.edges:
            if edge[0] == src and edge[1] == dst:
                return True
        return False

    def add_edge(self, src, dst):
        if self.has_edge(src, dst) or len(self.edges) >= MAX_EDGES:
            return False
        self.edges.append((src, dst))
        return True

    def drop_edge(self, src, dst):
        index = 0
        while index < len(self.edges):
            if self.edges[index][0] == src and self.edges[index][1] == dst:
                del self.edges[index]
                return True
            index += 1
        return False

    def drop_incident(self, nid):
        kept = []
        removed = 0
        for edge in self.edges:
            if edge[0] == nid or edge[1] == nid:
                removed += 1
            else:
                kept.append(edge)
        self.edges = kept
        return removed

    def outgoing(self, nid):
        result = []
        for edge in self.edges:
            if edge[0] == nid:
                result.append(edge[1])
        result.sort()
        return result

    def incoming(self, nid):
        result = []
        for edge in self.edges:
            if edge[1] == nid:
                result.append(edge[0])
        result.sort()
        return result

    def all_ids(self):
        result = []
        for node in self.nodes:
            result.append(node.id)
        result.sort()
        return result
