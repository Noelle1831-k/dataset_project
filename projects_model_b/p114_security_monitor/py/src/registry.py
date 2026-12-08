from domain import Node


class Registry:
    def __init__(self):
        self.items = {}

    def add(self, node):
        self.items[node.id] = node

    def get(self, node_id):
        return self.items.get(node_id)

    def remove(self, node_id):
        return self.items.pop(node_id, None)

    def all_nodes(self):
        return [self.items[key] for key in sorted(self.items)]

    def snapshot(self):
        return {key: node.copy() for key, node in self.items.items()}

    def restore(self, state):
        self.items = {key: node.copy() for key, node in state.items()}

    def count(self):
        return len(self.items)

    def active_count(self):
        return sum(1 for node in self.items.values() if node.state != "SUPPRESSED")


def find_node(registry, node_id):
    node = registry.get(node_id)
    return node if node is not None else None


def clone_nodes(nodes):
    return [node.copy() for node in nodes]
