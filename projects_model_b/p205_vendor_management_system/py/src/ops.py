"""Stateful vendor operations, policy gates and alert triggers."""

from domain import (UPDATE_FIELDS, MAX_CATEGORY, MAX_ID, MAX_NAME, SCORE_MAX,
                    SPEND_MAX, STATUS_SUSPENDED, TIER_MAX, TIER_MIN,
                    build_vendor, check_rating_policy, next_status,
                    valid_status)
from lexer import decode_int, valid_cell, valid_ident


def fail(code, detail):
    """Build a single canonical error line."""
    return ["ERR " + code + " " + detail]


def unknown_fields(kv, allowed):
    """Return the first unexpected key, or None."""
    for key in sorted(kv.keys()):
        if key not in allowed:
            return key
    return None


def op_register(reg, jrn, tok):
    """Create a vendor after full field validation."""
    kv = tok["kv"]
    if len(tok["pos"]) != 0:
        return fail("SYNTAX", "register takes key=value fields only")
    bad = unknown_fields(kv, ("id", "name", "tier", "category", "spend"))
    if bad is not None:
        return fail("ARG", "unknown field " + bad)
    for key in ("id", "name", "tier", "category", "spend"):
        if key not in kv:
            return fail("ARG", "missing " + key)
    vid = kv["id"]
    if not valid_ident(vid, MAX_ID):
        return fail("ARG", "invalid id")
    if not valid_cell(kv["name"], MAX_NAME):
        return fail("ARG", "invalid name")
    if not valid_cell(kv["category"], MAX_CATEGORY):
        return fail("ARG", "invalid category")
    ok, tier = decode_int(kv["tier"], TIER_MIN, TIER_MAX)
    if not ok:
        return fail("RANGE", "tier out of range")
    ok, spend = decode_int(kv["spend"], 0, SPEND_MAX)
    if not ok:
        return fail("RANGE", "spend out of range")
    if reg.has(vid):
        return fail("DUPLICATE", "id " + vid)
    jrn.record("REGISTER", reg.snapshot())
    vendor = build_vendor(vid, kv["name"], tier, kv["category"], spend,
                          reg.next_seq())
    reg.insert(vendor)
    return ["OK REGISTER id=" + vid + " tier=" + str(tier) + " spend=" + str(spend)
            + " status=" + vendor.status]


def op_update(reg, jrn, tok):
    """Mutate whitelisted vendor fields with explicit policy checks."""
    if len(tok["pos"]) != 1:
        return fail("SYNTAX", "update needs exactly one id")
    vid = tok["pos"][0]
    kv = tok["kv"]
    if len(kv) == 0:
        return fail("ARG", "no fields supplied")
    bad = unknown_fields(kv, UPDATE_FIELDS)
    if bad is not None:
        return fail("ARG", "unknown field " + bad)
    vendor = reg.get(vid)
    if vendor is None:
        return fail("NOT_FOUND", "id " + vid)
    changes = 0
    name = vendor.name
    tier = vendor.tier
    category = vendor.category
    spend = vendor.spend
    status = vendor.status
    if "name" in kv:
        if not valid_cell(kv["name"], MAX_NAME):
            return fail("ARG", "invalid name")
        name = kv["name"]
        changes += 1
    if "tier" in kv:
        ok, tier = decode_int(kv["tier"], TIER_MIN, TIER_MAX)
        if not ok:
            return fail("RANGE", "tier out of range")
        changes += 1
    if "category" in kv:
        if not valid_cell(kv["category"], MAX_CATEGORY):
            return fail("ARG", "invalid category")
        category = kv["category"]
        changes += 1
    if "spend" in kv:
        ok, spend = decode_int(kv["spend"], 0, SPEND_MAX)
        if not ok:
            return fail("RANGE", "spend out of range")
        changes += 1
    if "reason" in kv and "status" not in kv:
        return fail("ARG", "reason without status")
    if "status" in kv:
        if not valid_status(kv["status"]):
            return fail("ARG", "unknown status")
        status = kv["status"]
        if status == STATUS_SUSPENDED:
            reason = kv.get("reason", "")
            if len(reason) < 3:
                return fail("POLICY", "suspension requires reason")
        changes += 1
    if changes == 0:
        return fail("ARG", "no effective change")
    jrn.record("UPDATE", reg.snapshot())
    vendor.name = name
    vendor.tier = tier
    vendor.category = category
    reg.respend(vendor, spend)
    reg.restatus(vendor, status)
    return ["OK UPDATE id=" + vid + " fields=" + str(changes) + " status="
            + vendor.status + " perf=" + str(vendor.perf()) + " risk="
            + str(vendor.risk())]


def op_remove(reg, jrn, tok):
    """Delete a vendor, keeping a journal snapshot for replay."""
    if len(tok["pos"]) != 1 or len(tok["kv"]) != 0:
        return fail("SYNTAX", "remove needs exactly one id")
    vid = tok["pos"][0]
    if not reg.has(vid):
        return fail("NOT_FOUND", "id " + vid)
    jrn.record("REMOVE", reg.snapshot())
    reg.drop(vid)
    return ["OK REMOVE id=" + vid + " remaining=" + str(reg.count())]


def op_rate(reg, jrn, tok):
    """Append a performance rating and run the alert policy."""
    if len(tok["pos"]) != 1:
        return fail("SYNTAX", "rate needs exactly one id")
    vid = tok["pos"][0]
    bad = unknown_fields(tok["kv"], ("score",))
    if bad is not None:
        return fail("ARG", "unknown field " + bad)
    if "score" not in tok["kv"]:
        return fail("ARG", "missing score")
    ok, score = decode_int(tok["kv"]["score"], 0, SCORE_MAX)
    if not ok:
        return fail("RANGE", "score out of range")
    vendor = reg.get(vid)
    if vendor is None:
        return fail("NOT_FOUND", "id " + vid)
    blocked = check_rating_policy(vendor.status)
    if blocked is not None:
        return fail(blocked, "vendor suspended")
    jrn.record("RATE", reg.snapshot())
    vendor.scores.append(score)
    old_status = vendor.status
    new_status = next_status(old_status, score, vendor.spend, vendor.scores)
    reg.restatus(vendor, new_status)
    alerts = []
    if score < 40:
        alerts.append("ALERT LOW_SCORE id=" + vid + " score=" + str(score))
    if new_status != old_status and new_status == "PROBATION":
        alerts.append("ALERT PROBATION id=" + vid + " perf=" + str(vendor.perf()))
    if new_status != old_status and new_status == "SUSPENDED":
        alerts.append("ALERT SUSPENDED id=" + vid + " spend=" + str(vendor.spend))
    head = ("OK RATE id=" + vid + " score=" + str(score) + " perf="
            + str(vendor.perf()) + " status=" + vendor.status + " alerts="
            + str(len(alerts)))
    return [head] + alerts


def op_rollback(reg, jrn, tok):
    """Replay the journal backwards by N recorded transactions."""
    if len(tok["pos"]) != 0:
        return fail("SYNTAX", "rollback takes n only")
    bad = unknown_fields(tok["kv"], ("n",))
    if bad is not None:
        return fail("ARG", "unknown field " + bad)
    if "n" not in tok["kv"]:
        return fail("ARG", "missing n")
    ok, steps = decode_int(tok["kv"]["n"], 1, 10000)
    if not ok:
        return fail("RANGE", "n out of range")
    if not jrn.can_rollback(steps):
        return fail("ROLLBACK", "only " + str(jrn.depth()) + " snapshots available")
    count, snapshot = jrn.rollback(steps)
    if snapshot is not None:
        reg.restore(snapshot)
    return ["OK ROLLBACK steps=" + str(count) + " vendors=" + str(reg.count())]
