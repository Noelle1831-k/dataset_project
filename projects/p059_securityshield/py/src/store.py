"""In-memory entity store with linear lookup and hard capacity caps."""

from parser import CLASSES

MAX_DEVICES = 256
MAX_VULNS = 512
MAX_ATTEMPTS = 1024
MAX_UNDO = 1024
BUDGET_START = 500


def new_state():
    return {
        "devices": [],
        "vulns": [],
        "attempts": [],
        "undo": [],
        "budget": BUDGET_START,
    }


def find_device(state, dev_id):
    devices = state["devices"]
    i = 0
    while i < len(devices):
        if devices[i]["id"] == dev_id:
            return devices[i]
        i += 1
    return None


def find_vuln(state, vuln_id):
    vulns = state["vulns"]
    i = 0
    while i < len(vulns):
        if vulns[i]["vid"] == vuln_id:
            return vulns[i]
        i += 1
    return None


def device_vulns(state, dev_id):
    """All vulnerabilities recorded against one device, in report order."""
    out = []
    for vuln in state["vulns"]:
        if vuln["dev"] == dev_id:
            out.append(vuln)
    return out


def open_count(state, dev_id):
    total = 0
    for vuln in state["vulns"]:
        if vuln["dev"] == dev_id and not vuln["patched"]:
            total += 1
    return total


def patched_count(state, dev_id):
    total = 0
    for vuln in state["vulns"]:
        if vuln["dev"] == dev_id and vuln["patched"]:
            total += 1
    return total


def verdict_count(state, dev_id, verdict):
    total = 0
    for att in state["attempts"]:
        if att["dev"] == dev_id and att["verdict"] == verdict:
            total += 1
    return total


def add_device(state, dev_id, name, cls, crit):
    if len(state["devices"]) >= MAX_DEVICES:
        return False
    state["devices"].append(
        {"id": dev_id, "name": name, "cls": cls, "crit": crit}
    )
    return True


def add_vuln(state, dev_id, vuln_id, sev, cvss):
    if len(state["vulns"]) >= MAX_VULNS:
        return False
    state["vulns"].append(
        {
            "vid": vuln_id,
            "dev": dev_id,
            "sev": sev,
            "cvss": cvss,
            "patched": False,
        }
    )
    return True


def drop_vuln(state, vuln_id):
    vulns = state["vulns"]
    i = 0
    while i < len(vulns):
        if vulns[i]["vid"] == vuln_id:
            del vulns[i]
            return True
        i += 1
    return False


def drop_device(state, dev_id):
    """Remove a device together with every dependent record."""
    devices = state["devices"]
    i = 0
    while i < len(devices):
        if devices[i]["id"] == dev_id:
            del devices[i]
            break
        i += 1
    kept_vulns = [v for v in state["vulns"] if v["dev"] != dev_id]
    kept_atts = [a for a in state["attempts"] if a["dev"] != dev_id]
    state["vulns"] = kept_vulns
    state["attempts"] = kept_atts
    return True


def add_attempt(state, dev_id, verdict):
    if len(state["attempts"]) >= MAX_ATTEMPTS:
        return False
    state["attempts"].append({"dev": dev_id, "verdict": verdict})
    return True


def drop_last_attempt(state, dev_id):
    i = len(state["attempts"]) - 1
    while i >= 0:
        if state["attempts"][i]["dev"] == dev_id:
            del state["attempts"][i]
            return True
        i -= 1
    return False


def device_ids(state):
    return [d["id"] for d in state["devices"]]
