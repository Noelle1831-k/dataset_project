"""Shared output formatting plus whole-document aggregate statistics."""

from store import checksum


def err(code):
    """Uniform failure line; the engine keeps running afterwards."""
    return "ERR " + code


def ok_line(head, parts):
    """Join a command head with already-stringified fields."""
    text = "OK " + head
    for part in parts:
        text += " " + str(part)
    return text


def global_stats(store):
    """Aggregate over every live layer: pixels, sum, floor mean, checksum."""
    layers = store.count()
    pixels = 0
    total = 0
    acc = 0
    for lid in store.ids():
        layer = store.get(lid)
        pixels += len(layer.pixels)
        total += sum(layer.pixels)
        acc = (acc * 131 + checksum(layer)) % 1000003
    mean = total // pixels if pixels > 0 else 0
    return layers, pixels, total, mean, acc


def global_line(store):
    values = global_stats(store)
    return ok_line("STATS ALL", values)
