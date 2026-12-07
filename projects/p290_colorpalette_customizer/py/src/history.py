from store import Color, Palette
from store import MAX_HISTORY


def capture(store):
    snapshot = {}
    for pid in store.palettes:
        palette = store.palettes[pid]
        colors = [(color.r, color.g, color.b) for color in palette.colors]
        snapshot[pid] = (palette.name, colors)
    return snapshot


def record(store):
    if len(store.history) >= MAX_HISTORY:
        store.history.pop(0)
    store.history.append(capture(store))


def restore(store):
    if not store.history:
        return False
    snapshot = store.history.pop()
    store.palettes = {}
    for pid in snapshot:
        name, colors = snapshot[pid]
        palette = Palette(pid, name)
        palette.colors = [Color(r, g, b) for r, g, b in colors]
        store.palettes[pid] = palette
    return True
