"""State transitions for the error registry with inverse-action capture."""

from parser import parse_pos_id, parse_int, parse_message
from parser import severity_weight, valid_slug, valid_tag
from store import make_record, clone_record, MAX_TAGS

MAX_TS = 4102444800


def fail(code):
    return (code, None)


def mut_add(store, tokens):
    if len(tokens) < 7:
        return fail("ARG")
    rid = parse_pos_id(tokens[1])
    if rid is None:
        return fail("ID")
    if not valid_slug(tokens[2], 32):
        return fail("PROJ")
    if not valid_slug(tokens[3], 32):
        return fail("MOD")
    weight = severity_weight(tokens[4])
    if weight < 1:
        return fail("SEV")
    ts = parse_int(tokens[5])
    if ts is None or ts < 0 or ts > MAX_TS:
        return fail("TS")
    msg = parse_message(tokens, 6)
    if msg is None:
        return fail("MSG")
    if store.has(rid):
        return fail("DUP")
    if store.is_full():
        return fail("FULL")
    store.put(make_record(rid, tokens[2], tokens[3], tokens[4], ts, msg))
    res = {"action": "ADD", "id": rid, "inverse": {"op": "DEL", "id": rid}}
    res["reply"] = "OK " + str(rid)
    return ("", res)


def mut_update(store, tokens):
    if len(tokens) < 5:
        return fail("ARG")
    rid = parse_pos_id(tokens[1])
    if rid is None:
        return fail("ID")
    weight = severity_weight(tokens[2])
    if weight < 1:
        return fail("SEV")
    ts = parse_int(tokens[3])
    if ts is None or ts < 0 or ts > MAX_TS:
        return fail("TS")
    msg = parse_message(tokens, 4)
    if msg is None:
        return fail("MSG")
    rec = store.get(rid)
    if rec is None:
        return fail("NOENT")
    inv = {
        "op": "FIELDS",
        "id": rid,
        "sev": rec["sev"],
        "ts": rec["ts"],
        "msg": rec["msg"],
    }
    rec["sev"] = tokens[2]
    rec["ts"] = ts
    rec["msg"] = msg
    res = {"action": "UPDATE", "id": rid, "inverse": inv, "reply": "OK " + str(rid)}
    return ("", res)


def mut_tag(store, tokens):
    if len(tokens) != 3:
        return fail("ARG")
    rid = parse_pos_id(tokens[1])
    if rid is None:
        return fail("ID")
    tag = tokens[2]
    if not valid_tag(tag):
        return fail("TAG")
    rec = store.get(rid)
    if rec is None:
        return fail("NOENT")
    if tag in rec["tags"]:
        return ("", {"action": "TAG", "id": rid, "inverse": None, "reply": "OK " + str(rid) + " " + str(len(rec["tags"]))})
    if len(rec["tags"]) >= MAX_TAGS:
        return fail("CAP")
    rec["tags"].append(tag)
    inv = {"op": "RMTAG", "id": rid, "tag": tag}
    reply = "OK " + str(rid) + " " + str(len(rec["tags"]))
    return ("", {"action": "TAG", "id": rid, "inverse": inv, "reply": reply})


def mut_untag(store, tokens):
    if len(tokens) != 3:
        return fail("ARG")
    rid = parse_pos_id(tokens[1])
    if rid is None:
        return fail("ID")
    tag = tokens[2]
    if not valid_tag(tag):
        return fail("TAG")
    rec = store.get(rid)
    if rec is None:
        return fail("NOENT")
    if tag not in rec["tags"]:
        return fail("NOENT")
    rec["tags"].remove(tag)
    inv = {"op": "ADDTAG", "id": rid, "tag": tag}
    reply = "OK " + str(rid) + " " + str(len(rec["tags"]))
    return ("", {"action": "UNTAG", "id": rid, "inverse": inv, "reply": reply})


def mut_status(store, tokens, target):
    if len(tokens) != 2:
        return fail("ARG")
    rid = parse_pos_id(tokens[1])
    if rid is None:
        return fail("ID")
    rec = store.get(rid)
    if rec is None:
        return fail("NOENT")
    if rec["status"] == target:
        return fail("STATE")
    old = rec["status"]
    rec["status"] = target
    inv = {"op": "STATUS", "id": rid, "status": old}
    name = "RESOLVE" if target == "resolved" else "REOPEN"
    return ("", {"action": name, "id": rid, "inverse": inv, "reply": "OK " + str(rid)})


def mut_resolve(store, tokens):
    return mut_status(store, tokens, "resolved")


def mut_reopen(store, tokens):
    return mut_status(store, tokens, "open")


def mut_del(store, tokens):
    if len(tokens) != 2:
        return fail("ARG")
    rid = parse_pos_id(tokens[1])
    if rid is None:
        return fail("ID")
    rec = store.drop(rid)
    if rec is None:
        return fail("NOENT")
    inv = {"op": "RESTORE", "id": rid, "rec": clone_record(rec)}
    return ("", {"action": "DEL", "id": rid, "inverse": inv, "reply": "OK " + str(rid)})
