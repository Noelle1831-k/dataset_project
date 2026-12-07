from parser import parse_int, parse_range, parse_action


def cmd_list(engine, tokens, out):
    if len(tokens) < 2:
        out.append("ERR SYNTAX")
        return
    if tokens[1] == "events":
        list_events(engine, tokens, out)
    elif tokens[1] == "alerts":
        list_alerts(engine, tokens, out)
    else:
        out.append("ERR SYNTAX")


def list_events(engine, tokens, out):
    if len(tokens) != 5:
        out.append("ERR SYNTAX")
        return
    low = parse_range(tokens[2])
    high = parse_range(tokens[3])
    action = tokens[4]
    if low is None or high is None:
        out.append("ERR ARG")
        return
    if low > high:
        out.append("ERR RANGE")
        return
    if action != "*" and parse_action(action) is None:
        out.append("ERR ARG")
        return
    selected = []
    for event in engine.events:
        if event["bytes"] < low or event["bytes"] > high:
            continue
        if action != "*" and event["action"] != action:
            continue
        selected.append(event)
    out.append("OK EVENTS " + str(len(selected)))
    for event in selected:
        out.append("E %s %s %s %d %d %s" % (
            event["id"], event["src"], event["dst"],
            event["port"], event["bytes"], event["action"],
        ))


def list_alerts(engine, tokens, out):
    if len(tokens) != 3:
        out.append("ERR SYNTAX")
        return
    mode = tokens[2]
    if mode != "all" and mode != "pending":
        out.append("ERR ARG")
        return
    selected = []
    for alert in engine.alerts:
        if mode == "pending" and alert["acked"]:
            continue
        selected.append(alert)
    out.append("OK ALERTS " + str(len(selected)))
    for alert in selected:
        status = "acked" if alert["acked"] else "pending"
        out.append("A %s %s %s %d %d %s" % (
            alert["id"], alert["event_id"], alert["rule_id"],
            alert["severity"], alert["bytes"], status,
        ))


def query_count(engine, action):
    count = 0
    for event in engine.events:
        if action == "*" or event["action"] == action:
            count += 1
    return count
