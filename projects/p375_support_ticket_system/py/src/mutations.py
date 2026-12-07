"""State transitions for tickets and undoable batch purges."""

from parser import (MAX_AGENT_LEN, MAX_ID_LEN, make_subject, parse_minutes,
                    parse_priority, valid_code, valid_state)
from ranking import score
from store import Ticket


def create_ticket(store, args):
    if len(args) < 4:
        return False, "ERR SYNTAX"
    if not valid_code(args[0], MAX_ID_LEN):
        return False, "ERR ID"
    priority = parse_priority(args[1])
    if priority is None:
        return False, "ERR PRIORITY"
    minutes = parse_minutes(args[2])
    if minutes is None:
        return False, "ERR MINUTES"
    if not valid_code(args[3], MAX_AGENT_LEN):
        return False, "ERR AGENT"
    if store.find(args[0]) is not None:
        return False, "ERR DUP_ID"
    if store.count() >= store.capacity:
        return False, "ERR CAPACITY"
    subject = make_subject(args[4:])
    item = Ticket(args[0], priority, minutes, args[3], subject)
    store.add(item)
    return True, "OK CREATE %s %d" % (item.tid, score(item))


def update_ticket(store, args):
    if len(args) != 4:
        return False, "ERR SYNTAX"
    if not valid_code(args[0], MAX_ID_LEN):
        return False, "ERR ID"
    priority = parse_priority(args[1])
    if priority is None:
        return False, "ERR PRIORITY"
    minutes = parse_minutes(args[2])
    if minutes is None:
        return False, "ERR MINUTES"
    if not valid_state(args[3]):
        return False, "ERR STATE"
    item = store.find(args[0])
    if item is None:
        return False, "ERR NOT_FOUND"
    item.priority = priority
    item.minutes = minutes
    item.state = args[3]
    return True, "OK UPDATE %s %d" % (item.tid, score(item))


def assign_ticket(store, args):
    if len(args) != 2:
        return False, "ERR SYNTAX"
    if not valid_code(args[0], MAX_ID_LEN):
        return False, "ERR ID"
    if not valid_code(args[1], MAX_AGENT_LEN):
        return False, "ERR AGENT"
    item = store.find(args[0])
    if item is None:
        return False, "ERR NOT_FOUND"
    item.agent = args[1]
    return True, "OK ASSIGN %s %s" % (item.tid, item.agent)


def escalate_ticket(store, args):
    if len(args) != 1:
        return False, "ERR SYNTAX"
    if not valid_code(args[0], MAX_ID_LEN):
        return False, "ERR ID"
    item = store.find(args[0])
    if item is None:
        return False, "ERR NOT_FOUND"
    if item.state == "CLOSED":
        return False, "ERR STATE"
    if item.priority < 5:
        item.priority += 1
    item.escalated += 1
    return True, "OK ESCALATE %s %d %d" % (item.tid, item.priority, score(item))


def purge_tickets(store, args):
    if len(args) != 1:
        return False, "ERR SYNTAX"
    if not valid_state(args[0]):
        return False, "ERR STATE"
    removed = store.remove_state(args[0])
    return True, "OK PURGE %s %d" % (args[0], removed)
