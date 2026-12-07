from parser import (
    parse_ident,
    parse_port,
    parse_bytes,
    parse_action,
    parse_severity,
    parse_threshold,
)
from history import record_event_add, record_event_update, record_rule_add
from history import record_scan, record_ack


def rule_matches(rule, event):
    if rule["pattern"] == "*":
        return True
    return rule["pattern"] in event["src"]


def cmd_event(engine, tokens, out):
    if len(tokens) != 7:
        out.append("ERR SYNTAX")
        return
    event_id = parse_ident(tokens[1])
    src = parse_ident(tokens[2])
    dst = parse_ident(tokens[3])
    port = parse_port(tokens[4])
    byte_count = parse_bytes(tokens[5])
    action = parse_action(tokens[6])
    if None in (event_id, src, dst, port, byte_count, action):
        out.append("ERR ARG")
        return
    event = {
        "id": event_id,
        "src": src,
        "dst": dst,
        "port": port,
        "bytes": byte_count,
        "action": action,
    }
    index = engine.find_event(event_id)
    if index >= 0:
        if not record_event_update(engine, index, engine.events[index]):
            out.append("ERR CAPACITY")
            return
        engine.events[index] = event
    else:
        if not engine.event_capacity():
            out.append("ERR CAPACITY")
            return
        if not record_event_add(engine, len(engine.events)):
            out.append("ERR CAPACITY")
            return
        engine.events.append(event)
    out.append("OK EVENT " + event_id)


def cmd_rule(engine, tokens, out):
    if len(tokens) != 5:
        out.append("ERR SYNTAX")
        return
    rule_id = parse_ident(tokens[1])
    pattern = parse_ident(tokens[2])
    severity = parse_severity(tokens[3])
    threshold = parse_threshold(tokens[4])
    if None in (rule_id, pattern, severity, threshold):
        out.append("ERR ARG")
        return
    if engine.find_rule(rule_id) >= 0:
        out.append("ERR DUPLICATE")
        return
    if not engine.rule_capacity():
        out.append("ERR CAPACITY")
        return
    if not record_rule_add(engine, len(engine.rules)):
        out.append("ERR CAPACITY")
        return
    engine.rules.append({
        "id": rule_id,
        "pattern": pattern,
        "severity": severity,
        "threshold": threshold,
    })
    out.append("OK RULE " + rule_id)


def cmd_scan(engine, tokens, out):
    if len(tokens) != 1:
        out.append("ERR SYNTAX")
        return
    known = set()
    for alert in engine.alerts:
        known.add((alert["event_id"], alert["rule_id"]))
    new_count = 0
    for event in engine.events:
        for rule in engine.rules:
            pair = (event["id"], rule["id"])
            if pair in known:
                continue
            if rule_matches(rule, event) and event["bytes"] >= rule["threshold"]:
                new_count += 1
    if len(engine.alerts) + new_count > 8192:
        out.append("ERR CAPACITY")
        return
    if not record_scan(engine, len(engine.alerts)):
        out.append("ERR CAPACITY")
        return
    added = 0
    for event in engine.events:
        for rule in engine.rules:
            pair = (event["id"], rule["id"])
            if pair in known:
                continue
            if rule_matches(rule, event) and event["bytes"] >= rule["threshold"]:
                engine.alerts.append({
                    "id": "A" + str(engine.next_alert),
                    "event_id": event["id"],
                    "rule_id": rule["id"],
                    "severity": rule["severity"],
                    "bytes": event["bytes"],
                    "acked": False,
                })
                engine.next_alert += 1
                added += 1
    out.append("OK SCAN " + str(added))


def cmd_ack(engine, tokens, out):
    if len(tokens) != 2:
        out.append("ERR SYNTAX")
        return
    alert_id = parse_ident(tokens[1])
    if alert_id is None:
        out.append("ERR ARG")
        return
    index = engine.find_alert(alert_id)
    if index < 0:
        out.append("ERR NOT_FOUND")
        return
    if engine.alerts[index]["acked"]:
        out.append("ERR ALREADY_ACKED")
        return
    if not record_ack(engine, index):
        out.append("ERR CAPACITY")
        return
    engine.alerts[index]["acked"] = True
    out.append("OK ACK " + alert_id)
