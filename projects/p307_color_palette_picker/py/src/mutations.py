"""State transitions: photo creation, palette extraction and deletion."""

from parser import format_hex
from store import Photo
from ranking import build_palette


def add_photo(store, history, pid, colors):
    if store.has(pid):
        return ["ERR DUP"]
    history.record(store)
    store.insert(Photo(pid, colors))
    return ["OK PHOTO " + pid + " " + str(len(colors))]


def drop_photo(store, history, pid):
    if not store.has(pid):
        return ["ERR MISSING"]
    history.record(store)
    store.remove(pid)
    return ["OK DROP " + pid]


def extract_palette(store, history, pid, k):
    record = store.get(pid)
    if record is None:
        return ["ERR MISSING"]
    if k > record.color_count():
        return ["ERR RANGE"]
    history.record(store)
    palette = build_palette(record.colors, k)
    record.palette = palette
    return ["OK EXTRACT " + pid + " " + str(len(palette))]


def palette_entries(store, pid):
    record = store.get(pid)
    if record is None:
        return None
    return record.palette


def render_palette(record):
    lines = ["PALETTE " + record.pid + " " + str(len(record.palette))]
    for entry in record.palette:
        color = (entry[0], entry[1], entry[2])
        lines.append(format_hex(color) + " " + str(entry[3]))
    return lines
