"""Ticket entity, status policy, score weights, and escalation thresholds."""
from dataclasses import dataclass

CATEGORY_WEIGHTS = {"billing": 20, "technical": 30, "account": 10, "feature": 15, "other": 0}
STATUS_WEIGHTS = {"OPEN": 0, "WORKING": 10, "ESCALATED": 25, "RESOLVED": 40, "CLOSED": 50}
TERMINAL_STATUS = "CLOSED"


@dataclass
class Ticket:
    ticket_id: str
    agent: str
    priority: int
    category: str
    status: str
    updates: int = 0


def make_ticket(ticket_id, agent, priority, category):
    return Ticket(ticket_id, agent, priority, category, "OPEN", 0)


def compute_score(ticket):
    return ticket.priority * 20 + CATEGORY_WEIGHTS[ticket.category] + STATUS_WEIGHTS[ticket.status]


def escalation_threshold(ticket):
    if ticket.priority >= 5:
        return 3
    if ticket.priority == 4:
        return 4
    return 0


def should_auto_escalate(ticket):
    threshold = escalation_threshold(ticket)
    active = ticket.status in ("OPEN", "WORKING")
    return threshold > 0 and active and ticket.updates >= threshold


def status_change_allowed(current, target):
    if current == TERMINAL_STATUS:
        return False
    if current == target:
        return True
    if target == "OPEN":
        return current in ("WORKING", "RESOLVED")
    if target == "WORKING":
        return current in ("OPEN", "ESCALATED", "RESOLVED")
    if target == "ESCALATED":
        return current in ("OPEN", "WORKING")
    if target == "RESOLVED":
        return current in ("WORKING", "ESCALATED")
    if target == "CLOSED":
        return current == "RESOLVED"
    return False


def copy_ticket(ticket):
    if ticket is None:
        return None
    return Ticket(ticket.ticket_id, ticket.agent, ticket.priority,
                  ticket.category, ticket.status, ticket.updates)
