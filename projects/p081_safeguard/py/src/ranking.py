"""Deterministic multi-key ordering for risk listings and top-K reports."""

import functools


def rank_key(device):
    return (-device["risk"], device["trust"], device["id"])


def compare_devices(left, right):
    if left["risk"] != right["risk"]:
        return -1 if left["risk"] > right["risk"] else 1
    if left["trust"] != right["trust"]:
        return -1 if left["trust"] < right["trust"] else 1
    if left["id"] != right["id"]:
        return -1 if left["id"] < right["id"] else 1
    return 0


def sort_devices(devices):
    devices.sort(key=functools.cmp_to_key(compare_devices))
    return devices


def top_devices(devices, limit):
    ordered = sort_devices(devices)
    if limit >= len(ordered):
        return ordered
    return ordered[:limit]
