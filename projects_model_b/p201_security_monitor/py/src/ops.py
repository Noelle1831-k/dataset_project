"""Stateful flow operations, policy triggers and undo handling."""

import domain
import lexer
from registry import Registry
from journal import JournalLog


class OperationEngine:
    """Couples the flow registry with its transaction journal."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def register(self, pairs):
        """Create a scored flow and journal the pre-state."""
        lexer.require_keys(pairs, ("id", "src", "dst", "proto", "bytes", "port"))
        flow_id = lexer.validate_id(pairs["id"])
        src = lexer.validate_ip(pairs["src"])
        dst = lexer.validate_ip(pairs["dst"])
        proto = lexer.validate_proto(pairs["proto"])
        nbytes = lexer.validate_bytes(pairs["bytes"])
        port = lexer.validate_port(pairs["port"])
        if self.registry.get(flow_id) is not None:
            raise lexer.LexError("DUPLICATE")
        flow = domain.build_flow(flow_id, src, dst, proto, nbytes, port)
        self.journal.record("REGISTER", flow_id, self.registry.snapshot())
        self.registry.add(flow)
        return [render_ack("REGISTER", flow)]

    def update(self, pairs):
        """Revise byte volume and re-evaluate the threat policy."""
        lexer.require_keys(pairs, ("id", "bytes"))
        flow_id = lexer.validate_id(pairs["id"])
        nbytes = lexer.validate_bytes(pairs["bytes"])
        previous = self.registry.get(flow_id)
        if previous is None:
            raise lexer.LexError("NOT_FOUND")
        flow = domain.rescore_flow(previous, nbytes)
        self.journal.record("UPDATE", flow_id, self.registry.snapshot())
        self.registry.replace(flow)
        return [render_ack("UPDATE", flow)]

    def remove(self, pairs):
        """Delete a flow, journaling the state it occupied."""
        lexer.require_keys(pairs, ("id",))
        flow_id = lexer.validate_id(pairs["id"])
        if self.registry.get(flow_id) is None:
            raise lexer.LexError("NOT_FOUND")
        self.journal.record("REMOVE", flow_id, self.registry.snapshot())
        self.registry.remove(flow_id)
        return ["OK REMOVE id=%s remaining=%d" % (flow_id, self.registry.count())]

    def rollback(self, pairs):
        """Restore the newest snapshot; report the action that was undone."""
        lexer.require_keys(pairs, ())
        entry = self.journal.rollback()
        if entry is None:
            raise lexer.LexError("EMPTY_JOURNAL")
        self.registry.restore(entry["frames"])
        return ["OK ROLLBACK action=%s id=%s depth=%d"
                % (entry["action"], entry["id"], self.journal.depth())]


def render_ack(action, flow):
    """Compact acknowledgement shared by REGISTER and UPDATE."""
    return ("OK %s id=%s bytes=%d score=%d severity=%s alert=%d"
            % (action, flow.flow_id, flow.nbytes, flow.score, flow.severity, flow.alert))
