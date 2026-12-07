"""Stateful document operations, policy checks, and mutation responses."""

from domain import build_document, with_policy
from lexer import decode_amount, decode_retention, decode_security, valid_category, valid_id


class OperationEngine:
    """Apply mutations transactionally against a registry and journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, args):
        if len(args) != 5:
            return ["ERR SYNTAX"]
        doc_id, category = args[0], args[1]
        amount = decode_amount(args[2])
        retention = decode_retention(args[3])
        security = decode_security(args[4])
        if not valid_id(doc_id) or not valid_category(category):
            return ["ERR ARG"]
        if amount is None or retention is None or security is None:
            return ["ERR RANGE"]
        if self.registry.contains(doc_id):
            return ["ERR EXISTS"]
        doc = build_document(doc_id, category, amount, retention, security)
        if doc is None:
            return ["ERR ARG"]
        self.journal.record(self.registry)
        self.registry.insert(doc)
        return [f"OK REGISTERED {doc_id} amount={amount} retention={retention} security={security}"]

    def update(self, args):
        if len(args) != 4:
            return ["ERR SYNTAX"]
        doc_id = args[0]
        amount = decode_amount(args[1])
        retention = decode_retention(args[2])
        security = decode_security(args[3])
        if not valid_id(doc_id):
            return ["ERR ARG"]
        if amount is None or retention is None or security is None:
            return ["ERR RANGE"]
        current = self.registry.get(doc_id)
        if current is None:
            return ["ERR NOT_FOUND"]
        revised = with_policy(current, amount, retention, security)
        if revised is None:
            return ["ERR ARG"]
        self.journal.record(self.registry)
        self.registry.replace(revised)
        return [f"OK UPDATED {doc_id} version={revised.version}"]

    def remove(self, args):
        if len(args) != 1:
            return ["ERR SYNTAX"]
        doc_id = args[0]
        if not valid_id(doc_id):
            return ["ERR ARG"]
        if not self.registry.contains(doc_id):
            return ["ERR NOT_FOUND"]
        self.journal.record(self.registry)
        self.registry.delete(doc_id)
        return [f"OK REMOVED {doc_id}"]

    def rollback(self, args):
        if len(args) != 1:
            return ["ERR SYNTAX"]
        steps = self._decode_steps(args[0])
        if steps is None:
            return ["ERR RANGE"]
        if self.journal.depth() == 0:
            return ["ERR EMPTY"]
        applied = self.journal.rollback(self.registry, steps)
        return [f"OK ROLLBACK applied={applied} documents={self.registry.count()}"]

    @staticmethod
    def _decode_steps(token):
        from lexer import decode_steps
        value = decode_steps(token)
        return value
