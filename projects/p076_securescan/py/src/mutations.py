from parser import MAX_HASH, MAX_ID, MAX_RISK, MIN_ID, parse_int, valid_code, valid_kind, valid_name
from history import push


def add_asset(store, history, args):
    if len(args) != 5:
        return "ERR ARG"
    asset_id = parse_int(args[0], MIN_ID, MAX_ID)
    risk = parse_int(args[3], 0, MAX_RISK)
    baseline = parse_int(args[4], 0, MAX_HASH)
    if asset_id is None or risk is None or baseline is None:
        return "ERR ARG"
    if not valid_name(args[1]) or not valid_kind(args[2]):
        return "ERR ARG"
    if store.find(asset_id) is not None:
        return "ERR EXISTS"
    push(history, store, "ADD", asset_id)
    from store import Asset
    store.add_asset(Asset(asset_id, args[1], args[2], risk, baseline))
    return "OK ADD " + str(asset_id) + " " + str(risk) + " " + str(baseline)


def scan_asset(store, history, args):
    if len(args) != 3:
        return "ERR ARG"
    asset_id = parse_int(args[0], MIN_ID, MAX_ID)
    severity = parse_int(args[2], 1, 5)
    if asset_id is None or severity is None or not valid_code(args[1]):
        return "ERR ARG"
    asset = store.find(asset_id)
    if asset is None:
        return "ERR NOT_FOUND"
    push(history, store, "SCAN", asset_id)
    points = severity * 10
    asset.findings += 1
    asset.threat_points += points
    if severity > asset.max_severity:
        asset.max_severity = severity
    if severity >= 4:
        store.add_alert(asset_id, "THREAT", severity, args[1])
    return "OK SCAN " + str(asset_id) + " " + str(points) + " " + str(asset.findings)


def verify_asset(store, history, args):
    if len(args) != 2:
        return "ERR ARG"
    asset_id = parse_int(args[0], MIN_ID, MAX_ID)
    supplied_hash = parse_int(args[1], 0, MAX_HASH)
    if asset_id is None or supplied_hash is None:
        return "ERR ARG"
    asset = store.find(asset_id)
    if asset is None:
        return "ERR NOT_FOUND"
    push(history, store, "VERIFY", asset_id)
    asset.verify_count += 1
    asset.last_hash = supplied_hash
    if supplied_hash == asset.baseline_hash:
        asset.tampered = 0
        status = "SAME"
    else:
        asset.tampered = 1
        asset.drift += 1
        store.add_alert(asset_id, "INTEGRITY", 3, "HASH_CHANGED")
        status = "CHANGED"
    return "OK VERIFY " + str(asset_id) + " " + status + " " + str(asset.drift)


def update_asset(store, history, args):
    if len(args) != 2:
        return "ERR ARG"
    asset_id = parse_int(args[0], MIN_ID, MAX_ID)
    new_risk = parse_int(args[1], 0, MAX_RISK)
    if asset_id is None or new_risk is None:
        return "ERR ARG"
    asset = store.find(asset_id)
    if asset is None:
        return "ERR NOT_FOUND"
    old_risk = asset.risk
    push(history, store, "UPDATE", asset_id)
    asset.risk = new_risk
    return "OK UPDATE " + str(asset_id) + " " + str(old_risk) + " " + str(new_risk)


def delete_asset(store, history, args):
    if len(args) != 1:
        return "ERR ARG"
    asset_id = parse_int(args[0], MIN_ID, MAX_ID)
    if asset_id is None:
        return "ERR ARG"
    if store.find(asset_id) is None:
        return "ERR NOT_FOUND"
    push(history, store, "DELETE", asset_id)
    store.remove(asset_id)
    return "OK DELETE " + str(asset_id)
