"""Aggregate statistics and integer-safe report formatting."""

import query


def _median(values):
    if not values:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def stats_line(state):
    devices = list(state["devices"].values())
    total = len(devices)
    active = query.count_status(state, 0)
    quarantined = query.count_status(state, 1)
    scans = 0
    risk_sum = 0
    trust_sum = 0
    max_risk = 0
    risks = []
    for device in devices:
        scans += device["scans"]
        risk_sum += device["risk"]
        trust_sum += device["trust"]
        risks.append(device["risk"])
        if device["risk"] > max_risk:
            max_risk = device["risk"]
    risk_avg = risk_sum // total if total else 0
    trust_avg = trust_sum // total if total else 0
    median = _median(risks)
    return "STATS %d %d %d %d %d %d %d %d %d" % (
        total,
        active,
        quarantined,
        scans,
        risk_sum,
        risk_avg,
        trust_avg,
        max_risk,
        median,
    )
