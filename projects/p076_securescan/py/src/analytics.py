def score_of(asset):
    return asset.risk * 10 + asset.threat_points + asset.max_severity * 5 + asset.drift * 20


def report_stats(store, args):
    if len(args) != 0:
        return ["ERR ARG"]
    count = len(store.assets)
    total_risk = 0
    total_findings = 0
    total_drift = 0
    tampered = 0
    clean = 0
    maximum = 0
    for asset in store.assets.values():
        total_risk += asset.risk
        total_findings += asset.findings
        total_drift += asset.drift
        if asset.tampered == 1:
            tampered += 1
        if asset.findings == 0 and asset.drift == 0:
            clean += 1
        if asset.risk > maximum:
            maximum = asset.risk
    average = 0
    if count > 0:
        average = total_risk // count
    text = (
        "STATS assets="
        + str(count)
        + " findings="
        + str(total_findings)
        + " alerts="
        + str(len(store.alerts))
        + " avgRisk="
        + str(average)
        + " maxRisk="
        + str(maximum)
        + " drift="
        + str(total_drift)
        + " tampered="
        + str(tampered)
        + " clean="
        + str(clean)
    )
    return [text]


def report_alerts(store, args):
    from parser import parse_int
    if len(args) != 1:
        return ["ERR ARG"]
    limit = parse_int(args[0], 0, 1000)
    if limit is None:
        return ["ERR ARG"]
    chosen = []
    index = len(store.alerts) - 1
    while index >= 0 and len(chosen) < limit:
        chosen.append(store.alerts[index])
        index -= 1
    lines = ["ALERTS " + str(len(chosen))]
    for alert in chosen:
        lines.append(
            "ALERT "
            + str(alert.alert_id)
            + " "
            + alert.kind
            + " "
            + str(alert.asset_id)
            + " "
            + str(alert.severity)
            + " "
            + alert.detail
        )
    return lines


def asset_score_map(store):
    result = {}
    for asset in store.assets.values():
        result[asset.asset_id] = score_of(asset)
    return result
