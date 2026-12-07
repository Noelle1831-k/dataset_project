MAX_PALETTES = 16
MAX_COLORS = 64
MAX_HISTORY = 32


class Color:
    def __init__(self, r, g, b):
        self.r = r
        self.g = g
        self.b = b


class Palette:
    def __init__(self, pid, name):
        self.id = pid
        self.name = name
        self.colors = []


class Store:
    def __init__(self):
        self.palettes = {}
        self.history = []


def find_palette(store, pid):
    return store.palettes.get(pid)


def palette_count(store):
    return len(store.palettes)


def create_palette(store, pid, name):
    palette = Palette(pid, name)
    store.palettes[pid] = palette
    return palette


def append_color(palette, color):
    if len(palette.colors) >= MAX_COLORS:
        return -1
    palette.colors.append(color)
    return len(palette.colors) - 1


def replace_color(palette, index, color):
    if index < 0 or index >= len(palette.colors):
        return False
    palette.colors[index] = color
    return True
