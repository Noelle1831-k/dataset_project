"""Create, scan, verify, delete and configure transitions with invariant checks."""

from parser import parse_bounded, normalize_kind, normalize_hash
from store import clone_item
from history import push as push_undo

SIZE_MAX = 1000000000
KIND_BONUS = {"FILE": 0, "APP": 5, "SYS": 10}


def threat_score(item):
    acc = 0
    for ch in item["hash"]:
        acc = (acc * 31 + ord(ch)) % 10000
    size_penalty = item["size"] // 1024
    if size_penalty > 30:
        size_penalty = 30
    entropy = acc % 21
    probe = acc % 7
    total = item["severity"] + KIND_BONUS[item["kind"]]
    total += size_penalty + entropy + probe * 2
    if total > 100:
        total = 100
    if total < 0:
        total = 0
    return total


def findings_for(item, score):
    base = score // 20
    if item["size"] // 1024 >= 8:
        base += 1
    return base + item["tampered"]


def cmd_add(tokens, store):
    if len(tokens) != 5:
        return "ERR SYNTAX"
    status, item_id = parse_bounded(tokens[0], 1, 9999)
    if status == "syntax":
        return "ERR SYNTAX"
    if status == "range":
        return "ERR ARG"
    kind = normalize_kind(tokens[1])
    if not kind:
        return "ERR KIND"
    status, size = parse_bounded(tokens[2], 0, SIZE_MAX)
    if status == "syntax":
        return "ERR SYNTAX"
    if status == "range":
        return "ERR RANGE"
    digest = normalize_hash(tokens[3])
    if not digest:
        return "ERR ARG"
    status, severity = parse_bounded(tokens[4], 0, 100)
    if status == "syntax":
        return "ERR SYNTAX"
    if status == "range":
        return "ERR RANGE"
    if store.get(item_id) is not None:
        return "ERR DUP_ID"
    item = store.new_item(item_id, kind, size, digest, severity)
    push_undo(store, "ADD", None, item_id)
    store.put(item)
    return "OK ADD %d" % item_id


def cmd_scan(tokens, store):
    if len(tokens) != 1:
        return "ERR SYNTAX"
    status, item_id = parse_bounded(tokens[0], 1, 9999)
    if status == "syntax":
        return "ERR SYNTAX"
    if status == "range":
        return "ERR ARG"
    item = store.get(item_id)
    if item is None:
        return "ERR NOT_FOUND"
    push_undo(store, "SCAN", clone_item(item))
    score = threat_score(item)
    item["score"] = score
    item["status"] = "SCANNED"
    item["findings"] = findings_for(item, score)
    if score >= store.threshold or item["tampered"]:
        item["alerts"] += 1
        store.alerts += 1
        verdict = "ALERT"
    else:
        verdict = "CLEAR"
    return "SCAN %d SCORE %d FINDINGS %d %s" % (item_id, score, item["findings"], verdict)


def cmd_integrity(tokens, store):
    if len(tokens) != 2:
        return "ERR SYNTAX"
    status, item_id = parse_bounded(tokens[0], 1, 9999)
    if status == "syntax":
        return "ERR SYNTAX"
    if status == "range":
        return "ERR ARG"
    digest = normalize_hash(tokens[1])
    if not digest:
        return "ERR ARG"
    item = store.get(item_id)
    if item is None:
        return "ERR NOT_FOUND"
    push_undo(store, "INTEGRITY", clone_item(item))
    if digest == item["hash"]:
        item["tampered"] = 0
        return "INTEGRITY %d MATCH" % item_id
    item["tampered"] = 1
    item["alerts"] += 1
    store.alerts += 1
    return "INTEGRITY %d MISMATCH ALERT" % item_id


def cmd_del(tokens, store):
    if len(tokens) != 1:
        return "ERR SYNTAX"
    status, item_id = parse_bounded(tokens[0], 1, 9999)
    if status == "syntax":
        return "ERR SYNTAX"
    if status == "range":
        return "ERR ARG"
    item = store.get(item_id)
    if item is None:
        return "ERR NOT_FOUND"
    push_undo(store, "DEL", clone_item(item))
    store.remove(item_id)
    return "OK DEL %d" % item_id


def cmd_set(tokens, store):
    if len(tokens) != 1:
        return "ERR SYNTAX"
    status, value = parse_bounded(tokens[0], 0, 100)
    if status == "syntax":
        return "ERR SYNTAX"
    if status == "range":
        return "ERR RANGE"
    push_undo(store, "SET", None)
    store.threshold = value
    return "OK SET %d" % value
