"""Undo stack: records each mutation and replays its exact inverse."""


class History:
    def __init__(self):
        self.stack = []

    def depth(self):
        return len(self.stack)

    def record(self, op):
        self.stack.append(op)

    def clear(self):
        self.stack = []

    def undo(self, graph):
        if len(self.stack) == 0:
            return "ERR NOTHING_TO_UNDO"
        op = self.stack.pop()
        kind = op["kind"]
        if kind == "add_node":
            node_id = op["id"]
            for key in graph.incident_edges(node_id):
                graph.remove_edge(key[0], key[1])
            if graph.has_node(node_id):
                del graph.nodes[node_id]
                del graph.out[node_id]
                del graph.indeg[node_id]
            return "UNDO NODE " + node_id
        if kind == "add_edge":
            graph.remove_edge(op["src"], op["dst"])
            return "UNDO EDGE %s %s" % (op["src"], op["dst"])
        if kind == "del_edge":
            graph.add_edge(op["src"], op["dst"], op["label"], op["weight"])
            return "UNDO DELEDGE %s %s" % (op["src"], op["dst"])
        if kind == "del_node":
            node = op["node"]
            graph.add_node(node["id"], node["title"], node["color"], node["weight"])
            restored = 0
            for edge in op["edges"]:
                graph.add_edge(edge["src"], edge["dst"], edge["label"], edge["weight"])
                restored += 1
            return "UNDO DELNODE %s %d" % (op["id"], restored)
        return "ERR UNKNOWN_CMD"
