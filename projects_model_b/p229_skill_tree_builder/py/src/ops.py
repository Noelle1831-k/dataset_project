"""Stateful skill-tree operations and policy checks."""

from domain import make_node, need_ranks, prerequisite_ready, status_of
from registry import Registry


E_SYNTAX = "E_SYNTAX"
E_RANGE = "E_RANGE"
E_STATE = "E_STATE"
E_DUP = "E_DUP"
E_NOT_FOUND = "E_NOT_FOUND"
E_PREREQ = "E_PREREQ"
E_BUDGET = "E_BUDGET"
E_RANK = "E_RANK"
E_DEPENDENT = "E_DEPENDENT"


class OperationEngine:
    """Coordinates repository state, budget accounting, and mutation policy."""

    def __init__(self):
        self.registry = Registry()
        self.initialized = False
        self.budget = 0

    def init(self, budget):
        self.registry.reset()
        self.initialized = True
        self.budget = budget

    def remaining(self):
        return self.budget - self.registry.spent_points()

    def register_node(self, skill_id, tier, cost, max_rank, prereq):
        if self.registry.find(skill_id) is not None:
            return False, E_DUP
        if prereq is not None:
            parent = self.registry.find(prereq)
            if parent is None:
                return False, E_PREREQ
            if parent.tier >= tier:
                return False, E_PREREQ
        node = make_node(skill_id, tier, cost, max_rank, prereq)
        self.registry.add(node)
        return True, None

    def learn(self, skill_id, ranks):
        node = self.registry.find(skill_id)
        if node is None:
            return False, E_NOT_FOUND
        if node.ranks + ranks > node.max_rank:
            return False, E_RANK
        prereq = self.registry.find(node.prereq) if node.prereq is not None else None
        if not prerequisite_ready(node, prereq):
            return False, E_PREREQ
        charge = ranks * node.cost
        if charge > self.remaining():
            return False, E_BUDGET
        node.ranks += ranks
        return True, None

    def unlearn(self, skill_id, ranks):
        node = self.registry.find(skill_id)
        if node is None:
            return False, E_NOT_FOUND
        if ranks > node.ranks:
            return False, E_RANK
        for child in self.registry.nodes.values():
            if child.prereq == skill_id and child.ranks > 0:
                return False, E_DEPENDENT
        node.ranks -= ranks
        return True, None

    def node_status(self, node):
        parent = self.registry.find(node.prereq) if node.prereq is not None else None
        return status_of(node, parent)

    def missing_ranks(self, node):
        parent = self.registry.find(node.prereq) if node.prereq is not None else None
        return need_ranks(node, parent)

    def snapshot(self):
        return {
            "initialized": self.initialized,
            "budget": self.budget,
            "nodes": self.registry.dump(),
        }

    def restore(self, snapshot):
        self.initialized = snapshot["initialized"]
        self.budget = snapshot["budget"]
        self.registry.load(snapshot["nodes"])
