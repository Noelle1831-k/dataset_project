"""Indexed repository for placed pieces and occupancy queries."""

import search


class Registry:
    """Dictionary-backed piece index with collision and counter helpers."""

    def __init__(self):
        self.shapes = {}

    def clear(self):
        self.shapes = {}

    def find(self, piece_id):
        return self.shapes.get(piece_id)

    def add(self, shape):
        self.shapes[shape["id"]] = shape

    def remove(self, piece_id):
        return self.shapes.pop(piece_id, None)

    def count(self):
        return len(self.shapes)

    def used_cells(self):
        total = 0
        for shape in self.shapes.values():
            total += shape["n"]
        return total

    def occupancy(self, ignore_id=None):
        values = []
        for piece_id, shape in self.shapes.items():
            if piece_id != ignore_id:
                values.append(shape)
        return search.collect_cells(values)

    def collides(self, cells, ignore_id=None):
        occupied = self.occupancy(ignore_id)
        for cell in cells:
            if cell in occupied:
                return True
        return False

    def sorted_shapes(self):
        return search.sort_shapes(list(self.shapes.values()))
