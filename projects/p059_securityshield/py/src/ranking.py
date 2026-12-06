"""Deterministic risk scoring and multi-key top-K ranking."""

import store
from parser import class_base


def score_device(state, dev):
    """Exact integer exposure score for one device."""
    total = class_base(dev["cls"]) + dev["crit"] * 30
    for vuln in store.device_vulns(state, dev["id"]):
        if vuln["patched"]:
            total += 5
        else:
            total += vuln["sev"] * 20 + vuln["cvss"] // 100
    total += 15 * store.verdict_count(state, dev["id"], "BLOCK")
    total += 5 * store.verdict_count(state, dev["id"], "DENY")
    return total


def score_all(state):
    pairs = []
    for dev in state["devices"]:
        pairs.append((dev["id"], score_device(state, dev)))
    return pairs


def order_key(pair):
    """Score descending, then device id ascending."""
    return (-pair[1], pair[0])


def rank_devices(state, k):
    pairs = sorted(score_all(state), key=order_key)
    if k > len(pairs):
        k = len(pairs)
    return pairs[:k]


def filter_rank(state, cls, k):
    """Rank only devices of one class, keeping global deterministic order."""
    pairs = []
    for dev in state["devices"]:
        if dev["cls"] == cls:
            pairs.append((dev["id"], score_device(state, dev)))
    pairs = sorted(pairs, key=order_key)
    if k > len(pairs):
        k = len(pairs)
    return pairs[:k]
