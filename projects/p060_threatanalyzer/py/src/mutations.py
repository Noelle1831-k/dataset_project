"""State-changing command handlers with validation and journal recording."""

import parser
from store import make_threat


def add(store, history, args):
    if not parser.exact_args(args, 4):
        return "ERR ARGS"
    threat_id, severity_text, confidence_text, source = args
    if not parser.valid_id(threat_id):
        return "ERR ID"
    severity = parser.parse_int(severity_text, 1, 5)
    if severity is None:
        return "ERR SEV_RANGE"
    confidence = parser.parse_int(confidence_text, 0, 10000)
    if confidence is None:
        return "ERR CONF_RANGE"
    if store.find(threat_id) is not None:
        return "ERR DUP_ID"
    if store.full():
        return "ERR CAPACITY"
    record = make_threat(threat_id, severity, confidence, source)
    store.insert(record)
    history.record("ADD", record)
    return "OK ADD " + threat_id


def update(store, history, args):
    if not parser.exact_args(args, 3):
        return "ERR ARGS"
    threat_id, severity_text, confidence_text = args
    severity = parser.parse_int(severity_text, 1, 5)
    if severity is None:
        return "ERR SEV_RANGE"
    confidence = parser.parse_int(confidence_text, 0, 10000)
    if confidence is None:
        return "ERR CONF_RANGE"
    record = store.find(threat_id)
    if record is None:
        return "ERR NOT_FOUND"
    history.record("UPDATE", record)
    record["severity"] = severity
    record["confidence"] = confidence
    return "OK UPDATE " + threat_id


def triage(store, history, args):
    if not parser.exact_args(args, 2):
        return "ERR ARGS"
    threat_id, status_text = args
    status = parser.parse_status(status_text)
    if status < 0:
        return "ERR STATUS"
    record = store.find(threat_id)
    if record is None:
        return "ERR NOT_FOUND"
    if record["status"] == status:
        return "ERR SAME_STATE"
    history.record("TRIAGE", record)
    record["status"] = status
    return "OK TRIAGE " + threat_id + " " + status_text


def remove(store, history, args):
    if not parser.exact_args(args, 1):
        return "ERR ARGS"
    threat_id = args[0]
    record = store.find(threat_id)
    if record is None:
        return "ERR NOT_FOUND"
    history.record("REMOVE", record)
    store.remove(threat_id)
    return "OK REMOVE " + threat_id


def undo(store, history, args):
    if not parser.exact_args(args, 0):
        return "ERR ARGS"
    if history.empty():
        return "ERR EMPTY_HISTORY"
    threat_id = history.undo(store)
    if not threat_id:
        return "ERR CAPACITY"
    return "OK UNDO " + threat_id


def dispatch(store, history, command, args):
    """Route mutation-only commands; return None when not a mutation."""
    if command == "ADD":
        return add(store, history, args)
    if command == "UPDATE":
        return update(store, history, args)
    if command == "TRIAGE":
        return triage(store, history, args)
    if command == "REMOVE":
        return remove(store, history, args)
    if command == "UNDO":
        return undo(store, history, args)
    return None
