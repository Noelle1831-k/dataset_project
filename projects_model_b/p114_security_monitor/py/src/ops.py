from domain import node_from_pairs, parse_state, severity
from lexer import LexError, bounded_int, require_keys


class OperationEngine:
    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _commit(self):
        self.journal.commit(self.registry.snapshot())

    @staticmethod
    def _alert(node):
        level = severity(node.risk, node.state)
        if level == "NONE":
            return []
        return ["ALERT id=%s level=%s risk=%d" % (node.id, level, node.risk)]

    def register(self, pairs):
        node = node_from_pairs(pairs)
        if self.registry.get(node.id) is not None:
            return ["ERR EXISTS"]
        self.registry.add(node)
        self._commit()
        lines = ["OK registered id=%s rev=%d" % (node.id, self.journal.version)]
        return lines + self._alert(node)

    def update(self, pairs):
        require_keys(pairs, ("id", "risk", "state"), ("id",))
        if len(pairs) == 1:
            raise LexError("BAD_ARG")
        node = self.registry.get(pairs["id"])
        if node is None:
            return ["ERR NOT_FOUND"]
        risk = node.risk if "risk" not in pairs else bounded_int(pairs["risk"], "risk", 0, 1000)
        state = node.state if "state" not in pairs else parse_state(pairs["state"])
        node.risk, node.state = risk, state
        self._commit()
        lines = ["OK updated id=%s risk=%d state=%s rev=%d" %
                 (node.id, node.risk, node.state, self.journal.version)]
        return lines + self._alert(node)

    def remove(self, pairs):
        require_keys(pairs, ("id",), ("id",))
        node = self.registry.get(pairs["id"])
        if node is None:
            return ["ERR NOT_FOUND"]
        self.registry.remove(node.id)
        self._commit()
        return ["OK removed id=%s rev=%d" % (node.id, self.journal.version)]

    def rollback(self, pairs):
        require_keys(pairs, ("rev",), ("rev",))
        target = bounded_int(pairs["rev"], "rev", 0, 1000000000)
        state = self.journal.rollback(target)
        self.registry.restore(state)
        return ["OK rollback rev=%d nodes=%d" % (target, self.registry.count())]
