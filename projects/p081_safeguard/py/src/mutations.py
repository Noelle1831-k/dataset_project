"""State transitions for devices, scans, and trust patches."""

import store


def create_device(state, device_id, trust):
    if store.device_count(state) >= store.MAX_DEVICES:
        return False, "ERR LIMIT"
    if store.find_device(state, device_id) is not None:
        return False, "ERR EXISTS"
    device = store.make_device(device_id, trust)
    state["devices"][device_id] = device
    return True, "OK DEVICE %s %d" % (device_id, trust)


def scan_device(state, device_id, severity, duration):
    device = store.find_device(state, device_id)
    if device is None:
        return False, "ERR NOTFOUND"
    gain = severity * 2 + duration // 50
    device["risk"] = min(1000, device["risk"] + gain)
    loss = severity // 3
    device["trust"] = max(0, device["trust"] - loss)
    device["scans"] += 1
    device["last_sev"] = severity
    store.refresh_status(device)
    line = "OK SCAN %s %d %d %d %d" % (
        device_id,
        device["trust"],
        device["risk"],
        device["status"],
        device["scans"],
    )
    return True, line


def patch_trust(state, device_id, delta):
    device = store.find_device(state, device_id)
    if device is None:
        return False, "ERR NOTFOUND"
    adjusted = device["trust"] + delta
    if adjusted > 1000:
        adjusted = 1000
    elif adjusted < 0:
        adjusted = 0
    device["trust"] = adjusted
    store.refresh_status(device)
    line = "OK PATCH %s %d %d %d" % (
        device_id,
        device["trust"],
        device["risk"],
        device["status"],
    )
    return True, line
