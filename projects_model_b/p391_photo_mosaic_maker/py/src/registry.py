"""Indexed repositories for source tiles and mosaic canvases."""
from domain import Mosaic, Tile


class Repository:
    """Dictionary-backed store with O(1) id lookup."""

    def __init__(self):
        self.tiles = {}
        self.mosaics = {}

    def put_tile(self, tid, r, g, b, stock):
        tile = self.tiles.get(tid)
        if tile is None:
            self.tiles[tid] = Tile(tid, r, g, b, stock)
            return self.tiles[tid]
        tile.r = r
        tile.g = g
        tile.b = b
        tile.stock = stock
        return tile

    def tile(self, tid):
        return self.tiles.get(tid)

    def mosaic(self, mid):
        return self.mosaics.get(mid)

    def add_mosaic(self, mid, cols, rows, mode):
        mosaic = Mosaic(mid, cols, rows, mode, [None] * (cols * rows))
        self.mosaics[mid] = mosaic
        return mosaic

    def tile_ids(self):
        """Registered tile ids in ascending order."""
        return sorted(self.tiles.keys())

    def mosaic_ids(self):
        return sorted(self.mosaics.keys())

    def total_tiles(self):
        return len(self.tiles)

    def total_stock(self):
        total = 0
        for tid in self.tiles:
            total += self.tiles[tid].stock
        return total

    def filled_count(self, mosaic):
        filled = 0
        for cell in mosaic.cells:
            if cell is not None:
                filled += 1
        return filled

    def free_cells(self, mosaic):
        return mosaic.count() - self.filled_count(mosaic)
