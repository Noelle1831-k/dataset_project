"""Read-side commands: single-alert lookup and filtered range scans."""

from parser import parse_int, valid_id, valid_type


def alert_line(alert):
    return "ALERT %s %s %d %s %d %s" % (alert.aid, alert.atype, alert.severity,
                                        alert.src, alert.score, alert.status)


def apply_show(store, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    aid = args[0]
    if not valid_id(aid):
        return ["ERR ID"]
    alert = store.get(aid)
    if alert is None:
        return ["ERR MISSING"]
    return [alert_line(alert)]


def apply_query(store, args):
    if len(args) != 3:
        return ["ERR SYNTAX"]
    lo = parse_int(args[0])
    hi = parse_int(args[1])
    if lo is None or hi is None:
        return ["ERR ARG"]
    if lo < 1 or hi > 5 or lo > hi:
        return ["ERR RANGE"]
    wanted = args[2]
    if wanted != "ALL" and not valid_type(wanted):
        return ["ERR TYPE"]
    rows = []
    for alert in store.sorted_alerts():
        if alert.severity < lo or alert.severity > hi:
            continue
        if wanted != "ALL" and alert.atype != wanted:
            continue
        rows.append(alert)
    rows.sort(key=lambda item: (-item.score, item.aid))
    lines = ["QUERY " + str(len(rows))]
    for alert in rows:
        lines.append(alert_line(alert))
    return lines
