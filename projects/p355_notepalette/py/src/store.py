"""Palette container, lookup helpers and deep snapshot cloning."""

from parser import parse_hex


class Store:
    def __init__(self):
        self.palettes = {}

    def get(self, pid):
        return self.palettes.get(pid)

    def exists(self, pid):
        return pid in self.palettes

    def create(self, pid, name, cat):
        pal = {"id": pid, "name": name, "cat": cat, "colors": []}
        self.palettes[pid] = pal
        return pal

    def drop(self, pid):
        if pid in self.palettes:
            del self.palettes[pid]
            return True
        return False

    def ids(self):
        keys = list(self.palettes.keys())
        keys.sort()
        return keys

    def count(self):
        return len(self.palettes)

    def color_total(self):
        total = 0
        for pid in self.ids():
            total += len(self.palettes[pid]["colors"])
        return total

    def each_color(self):
        rows = []
        for pid in self.ids():
            colors = self.palettes[pid]["colors"]
            index = 0
            while index < len(colors):
                rows.append((pid, index, colors[index]))
                index += 1
        return rows

    def clone(self):
        copy = Store()
        for pid, pal in self.palettes.items():
            colors = []
            for col in pal["colors"]:
                colors.append(dict(col))
            copy.palettes[pid] = {"id": pal["id"], "name": pal["name"],
                                  "cat": pal["cat"], "colors": colors}
        return copy

    def restore(self, snapshot):
        self.palettes = snapshot.clone().palettes


def make_color(hex_tok, note):
    rgb = parse_hex(hex_tok)
    if rgb is None:
        return None
    r, g, b = rgb
    return {"hex": hex_tok.upper(), "r": r, "g": g, "b": b, "note": note}
