"""Filtered listing and per-device open-vulnerability reports."""

import ranking
import store


def select(state, cls):
    """Devices of one class, or every device for the ALL selector."""
    out = []
    for dev in state["devices"]:
        if cls == "ALL" or dev["cls"] == cls:
            out.append(dev)
    return out


def render_list(state, cls):
    chosen = select(state, cls)
    chosen.sort(key=lambda dev: dev["id"])
    lines = ["LIST " + str(len(chosen))]
    for dev in chosen:
        score = ranking.score_device(state, dev)
        opens = store.open_count(state, dev["id"])
        lines.append(
            dev["id"]
            + " "
            + dev["cls"]
            + " "
            + str(dev["crit"])
            + " "
            + str(score)
            + " "
            + str(opens)
        )
    return lines


def render_open(state, dev_id):
    """Open vulnerabilities for a device, ordered by descending severity."""
    vulns = store.device_vulns(state, dev_id)
    opens = [v for v in vulns if not v["patched"]]
    opens.sort(key=lambda v: (-v["sev"], -v["cvss"], v["vid"]))
    lines = ["OPEN " + str(len(opens))]
    for vuln in opens:
        lines.append(
            vuln["vid"] + " " + str(vuln["sev"]) + " " + str(vuln["cvss"])
        )
    return lines
