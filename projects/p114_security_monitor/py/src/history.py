def record_event_add(engine, index):
    if not engine.history_capacity():
        return False
    engine.history.append({"kind": "event", "index": index, "created": True})
    return True


def record_event_update(engine, index, old_event):
    if not engine.history_capacity():
        return False
    engine.history.append({
        "kind": "event",
        "index": index,
        "created": False,
        "old": dict(old_event),
    })
    return True


def record_rule_add(engine, index):
    if not engine.history_capacity():
        return False
    engine.history.append({"kind": "rule", "index": index})
    return True


def record_scan(engine, first_alert):
    if not engine.history_capacity():
        return False
    engine.history.append({"kind": "scan", "index": first_alert})
    return True


def record_ack(engine, index):
    if not engine.history_capacity():
        return False
    engine.history.append({"kind": "ack", "index": index})
    return True


def undo_last(engine):
    if not engine.history:
        return None
    entry = engine.history.pop()
    kind = entry["kind"]
    if kind == "event":
        index = entry["index"]
        if entry["created"]:
            engine.remove_event(index)
        else:
            engine.events[index] = dict(entry["old"])
        return "event"
    if kind == "rule":
        engine.remove_rule(entry["index"])
        return "rule"
    if kind == "scan":
        del engine.alerts[entry["index"]:]
        return "scan"
    if kind == "ack":
        engine.alerts[entry["index"]]["acked"] = False
        return "ack"
    return None
