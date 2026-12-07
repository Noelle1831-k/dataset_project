"""Predicate filtering, status scans, and stable ID-ordered listings."""

import parser
from store import STATUS_NAMES


def matches(record, status_code, minimum_severity):
    """Apply both filters without mutating the stored entity."""
    if status_code >= 0 and record["status"] != status_code:
        return False
    if record["severity"] < minimum_severity:
        return False
    return True


def list_threats(store, args):
    if not parser.exact_args(args, 2):
        return ["ERR ARGS"]
    status_text, severity_text = args
    if status_text == "ALL":
        status_code = -1
    else:
        status_code = parser.parse_status(status_text)
        if status_code < 0:
            return ["ERR STATUS"]
    minimum_severity = parser.parse_int(severity_text, 1, 5)
    if minimum_severity is None:
        return ["ERR SEV_RANGE"]
    selected = []
    for record in store.items:
        if matches(record, status_code, minimum_severity):
            selected.append(record)
    selected.sort(key=lambda record: record["id"])
    lines = ["LIST " + str(len(selected))]
    for record in selected:
        lines.append(" ".join([
            record["id"], str(record["severity"]), str(record["confidence"]),
            STATUS_NAMES[record["status"]], record["source"]]))
    return lines


def scan_for_status(store, wanted):
    """Small reusable scan used by report callers and boundary probes."""
    found = []
    for record in store.items:
        if record["status"] == wanted:
            found.append(record)
    return found


def first_above(store, threshold):
    for record in store.items:
        if record["confidence"] > threshold:
            return record
    return None
