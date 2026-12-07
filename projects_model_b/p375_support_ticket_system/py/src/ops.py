"""Stateful ticket operations, policy checks, and rollback application."""
from domain import make_ticket, copy_ticket, compute_score, escalation_threshold
from domain import should_auto_escalate, status_change_allowed
from lexer import valid_id, valid_agent, valid_priority, valid_category, valid_status, decode_int
import metrics


def _err(code):
    return ["ERR " + code]


def _only(pairs, allowed):
    return not any(key not in allowed for key in pairs)


class OperationEngine:
    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, pairs):
        if set(pairs) != {"id", "agent", "priority", "category"}:
            return _err("SYNTAX")
        ticket_id, agent = pairs["id"], pairs["agent"]
        priority, category = valid_priority(pairs["priority"]), valid_category(pairs["category"])
        if not valid_id(ticket_id) or not valid_agent(agent) or priority is None or category is None:
            return _err("ARG")
        if self.registry.has(ticket_id):
            return _err("EXISTS")
        ticket = make_ticket(ticket_id, agent, priority, category)
        self.journal.record("CREATE", ticket_id, None)
        self.registry.add(ticket)
        return ["OK REGISTER id=%s score=%d status=%s" % (ticket_id, compute_score(ticket), ticket.status)]

    def update(self, pairs):
        if "id" not in pairs or not _only(pairs, {"id", "agent", "priority", "status"}):
            return _err("SYNTAX")
        if set(pairs) == {"id"}:
            return _err("ARG")
        ticket = self.registry.get(pairs["id"])
        if ticket is None:
            return _err("NOT_FOUND")
        if ticket.status == "CLOSED":
            return _err("STATE")
        target_agent = ticket.agent
        target_priority = ticket.priority
        target_status = ticket.status
        if "agent" in pairs:
            if not valid_agent(pairs["agent"]):
                return _err("ARG")
            target_agent = pairs["agent"]
        if "priority" in pairs:
            target_priority = valid_priority(pairs["priority"])
            if target_priority is None:
                return _err("ARG")
        if "status" in pairs:
            target_status = valid_status(pairs["status"])
            if target_status is None:
                return _err("ARG")
            if not status_change_allowed(ticket.status, target_status):
                return _err("STATE")
        before = copy_ticket(ticket)
        ticket.agent = target_agent
        ticket.priority = target_priority
        ticket.status = target_status
        ticket.updates += 1
        if "status" not in pairs and should_auto_escalate(ticket):
            ticket.status = "ESCALATED"
        self.journal.record("UPDATE", ticket.ticket_id, before)
        return ["OK UPDATE id=%s score=%d status=%s updates=%d"
                % (ticket.ticket_id, compute_score(ticket), ticket.status, ticket.updates)]

    def remove(self, pairs):
        if set(pairs) != {"id"} or not valid_id(pairs.get("id")):
            return _err("SYNTAX")
        ticket = self.registry.get(pairs["id"])
        if ticket is None:
            return _err("NOT_FOUND")
        self.journal.record("REMOVE", ticket.ticket_id, ticket)
        self.registry.remove(ticket.ticket_id)
        return ["OK REMOVE id=%s" % ticket.ticket_id]

    def rollback(self, pairs):
        if not _only(pairs, {"steps"}):
            return _err("SYNTAX")
        steps = decode_int(pairs.get("steps", "1"))
        if steps is None or steps < 1 or steps > 50:
            return _err("ARG")
        if self.journal.size() == 0:
            return _err("EMPTY")
        if not self.journal.can_rewind(steps):
            return _err("RANGE")
        for action, ticket_id, before in self.journal.rewind(steps):
            if action == "CREATE":
                self.registry.remove(ticket_id)
            else:
                self.registry.put(copy_ticket(before))
        return ["OK ROLLBACK steps=%d" % steps]

    def inspect(self, pairs):
        if set(pairs) != {"id"} or not valid_id(pairs.get("id")):
            return _err("SYNTAX")
        ticket = self.registry.get(pairs["id"])
        if ticket is None:
            return _err("NOT_FOUND")
        return [metrics.render_inspection(ticket, escalation_threshold(ticket))]
