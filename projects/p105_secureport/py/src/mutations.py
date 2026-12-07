"""State transitions for the port registry with invariant and alert checks."""

import parser
import store
import history


def add_port(registry, hist, args):
    if len(args) != 5:
        return ["ERR ARG"]
    pid = args[0]
    if not parser.valid_id(pid):
        return ["ERR ARG"]
    proto = args[2]
    if not parser.valid_proto(proto):
        return ["ERR PROTO"]
    action = args[3]
    if not parser.valid_action(action):
        return ["ERR ACTION"]
    port = parser.parse_int(args[1])
    score = parser.parse_int(args[4])
    if port is None or score is None:
        return ["ERR INT"]
    if not parser.port_in_range(port) or not parser.score_in_range(score):
        return ["ERR RANGE"]
    if store.find_by_id(registry, pid) is not None:
        return ["ERR DUP"]
    if store.find_by_binding(registry, port, proto) is not None:
        return ["ERR BUSY"]
    if store.is_full(registry):
        return ["ERR FULL"]
    item = store.new_port(pid, port, proto, action, score)
    store.insert_port(registry, item)
    history.push(hist, "ADD", pid, store.copy_port(item))
    return [f"OK ADD {pid} {port} {proto} {action} {score}"]


def update_port(registry, hist, args):
    if len(args) != 3:
        return ["ERR ARG"]
    pid, field, value = args
    if not parser.valid_id(pid):
        return ["ERR ARG"]
    item = store.find_by_id(registry, pid)
    if item is None:
        return ["ERR NOENT"]
    if field not in parser.FIELDS:
        return ["ERR FIELD"]
    snapshot = store.copy_port(item)
    shown = value
    if field == "score":
        score = parser.parse_int(value)
        if score is None:
            return ["ERR INT"]
        if not parser.score_in_range(score):
            return ["ERR RANGE"]
        item["score"] = score
        shown = str(score)
    elif field == "action":
        if not parser.valid_action(value):
            return ["ERR ACTION"]
        item["action"] = value
    else:
        if not parser.valid_proto(value):
            return ["ERR PROTO"]
        if value != item["proto"]:
            other = store.find_by_binding(registry, item["port"], value)
            if other is not None:
                return ["ERR BUSY"]
        item["proto"] = value
    history.push(hist, "UPD", pid, snapshot)
    return [f"OK UPD {pid} {field} {shown}"]


def delete_port(registry, hist, args):
    if len(args) != 1:
        return ["ERR ARG"]
    pid = args[0]
    if not parser.valid_id(pid):
        return ["ERR ARG"]
    item = store.find_by_id(registry, pid)
    if item is None:
        return ["ERR NOENT"]
    snapshot = store.copy_port(item)
    store.remove_port(registry, pid)
    history.push(hist, "DEL", pid, snapshot)
    return [f"OK DEL {pid}"]


def connect(registry, hist, args):
    if len(args) != 3:
        return ["ERR ARG"]
    pid = args[0]
    if not parser.valid_id(pid):
        return ["ERR ARG"]
    item = store.find_by_id(registry, pid)
    if item is None:
        return ["ERR NOENT"]
    nbytes = parser.parse_int(args[1])
    if nbytes is None:
        return ["ERR INT"]
    if not parser.bytes_in_range(nbytes):
        return ["ERR RANGE"]
    verdict = args[2]
    if not parser.valid_verdict(verdict):
        return ["ERR VERDICT"]
    snapshot = store.copy_port(item)
    item["hits"] += 1
    item["bytes"] += nbytes
    if verdict == "DENY":
        item["denied"] += 1
        raised = item["score"] + 4 + nbytes // 512
        if raised > parser.MAX_SCORE:
            raised = parser.MAX_SCORE
        item["score"] = raised
        if item["action"] == "ALLOW" and raised >= 700:
            item["action"] = "BLOCK"
    else:
        item["accepted"] += 1
        if item["score"] > 0:
            item["score"] -= 1
    history.push(hist, "CONN", pid, snapshot)
    return [f"OK CONN {pid} {item['hits']} {item['score']} {item['action']}"]
