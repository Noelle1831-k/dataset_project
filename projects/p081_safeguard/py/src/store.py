"""Device container, snapshots, and derived status rules."""

MAX_DEVICES = 256


def new_state():
    return {"devices": {}}


def status_for(risk, trust):
    if risk >= 700 or trust <= 150:
        return 1
    return 0


def refresh_status(device):
    device["status"] = status_for(device["risk"], device["trust"])
    return device["status"]


def make_device(device_id, trust):
    return {
        "id": device_id,
        "trust": trust,
        "risk": 0,
        "status": status_for(0, trust),
        "scans": 0,
        "last_sev": 0,
    }


def find_device(state, device_id):
    return state["devices"].get(device_id)


def device_count(state):
    return len(state["devices"])


def snapshot(state):
    copied = {}
    for key, value in state["devices"].items():
        copied[key] = dict(value)
    return {"devices": copied}


def restore(state, saved):
    state["devices"] = saved["devices"]


def format_device(device):
    return "DEV %s %d %d %d %d %d" % (
        device["id"],
        device["trust"],
        device["risk"],
        device["status"],
        device["scans"],
        device["last_sev"],
    )
