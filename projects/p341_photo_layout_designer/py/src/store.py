"""Tile store: entity container, id map and canvas state."""

DEFAULT_W = 1200
DEFAULT_H = 800


class Tile(object):
    """One framed photo tile on the canvas."""

    def __init__(self, tid, x, y, w, h, z, border, tone):
        self.tid = tid
        self.x = x
        self.y = y
        self.w = w
        self.h = h
        self.z = z
        self.border = border
        self.tone = tone

    def clone(self):
        return Tile(self.tid, self.x, self.y, self.w, self.h,
                    self.z, self.border, self.tone)

    def area(self):
        return self.w * self.h

    def outer_area(self):
        return (self.w + 2 * self.border) * (self.h + 2 * self.border)


class Store(object):
    """Holds the canvas geometry and the tile collection."""

    def __init__(self):
        self.cw = DEFAULT_W
        self.ch = DEFAULT_H
        self.tiles = {}
        self.order = []

    def reset(self):
        self.tiles = {}
        self.order = []

    def count(self):
        return len(self.order)

    def has(self, tid):
        return tid in self.tiles

    def get(self, tid):
        return self.tiles.get(tid, None)

    def add_tile(self, tile):
        self.tiles[tile.tid] = tile
        self.order.append(tile.tid)

    def drop_tile(self, tid):
        if tid in self.tiles:
            del self.tiles[tid]
        keep = []
        for item in self.order:
            if item != tid:
                keep.append(item)
        self.order = keep

    def ids(self):
        return list(self.order)

    def all_tiles(self):
        out = []
        for tid in self.order:
            tile = self.tiles.get(tid, None)
            if tile is not None:
                out.append(tile)
        return out

    def rebuild(self, tiles):
        self.tiles = {}
        self.order = []
        for tile in tiles:
            self.add_tile(tile)
