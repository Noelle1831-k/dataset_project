"""Collage canvas and tile container with deterministic indexing."""

MAX_TILES = 256


class Store:
    def __init__(self):
        self.active = False
        self.width = 0
        self.height = 0
        self.background = 0
        self.tiles = {}

    def reset(self, width, height, background):
        self.active = True
        self.width = width
        self.height = height
        self.background = background
        self.tiles = {}

    def has_canvas(self):
        return self.active

    def get(self, tile_id):
        return self.tiles.get(tile_id)

    def count(self):
        return len(self.tiles)

    def all_tiles(self):
        result = []
        for tile_id in sorted(self.tiles):
            result.append(self.tiles[tile_id].copy())
        return result

    def insert(self, tile):
        if tile["id"] in self.tiles:
            return False
        if len(self.tiles) >= MAX_TILES:
            return False
        self.tiles[tile["id"]] = tile.copy()
        return True

    def replace(self, tile):
        self.tiles[tile["id"]] = tile.copy()

    def erase(self, tile_id):
        if tile_id not in self.tiles:
            return False
        del self.tiles[tile_id]
        return True


def effective_size(tile):
    if tile["rot"] % 180 == 0:
        rotated_w = tile["w"]
        rotated_h = tile["h"]
    else:
        rotated_w = tile["h"]
        rotated_h = tile["w"]
    outer_w = rotated_w + 2 * tile["border"]
    outer_h = rotated_h + 2 * tile["border"]
    return outer_w, outer_h


def tile_area(tile):
    outer_w, outer_h = effective_size(tile)
    return outer_w * outer_h


def copy_tile(tile):
    return {
        "id": tile["id"],
        "x": tile["x"],
        "y": tile["y"],
        "w": tile["w"],
        "h": tile["h"],
        "rot": tile["rot"],
        "border": tile["border"],
    }


def footprint(tile):
    outer_w, outer_h = effective_size(tile)
    return tile["x"], tile["y"], tile["x"] + outer_w, tile["y"] + outer_h
