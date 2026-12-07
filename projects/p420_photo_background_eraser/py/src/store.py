"""Canvas container, engine state and snapshot/restore primitives."""

from parser import capacity_ok


class Canvas:
    """Row-major alpha grid; value 1 keeps the pixel, 0 erases it."""

    __slots__ = ("w", "h", "cells")

    def __init__(self, width, height, fill):
        self.w = width
        self.h = height
        self.cells = [fill] * (width * height)

    def index(self, x, y):
        return y * self.w + x

    def get(self, x, y):
        return self.cells[self.index(x, y)]

    def put(self, x, y, value):
        self.cells[self.index(x, y)] = value

    def inside(self, x, y):
        if x < 0 or y < 0:
            return False
        if x >= self.w or y >= self.h:
            return False
        return True

    def clone(self):
        copy = Canvas(self.w, self.h, 0)
        copy.cells = list(self.cells)
        return copy

    def area(self):
        return self.w * self.h


class Engine:
    """Mutable aggregate handed to every command handler."""

    __slots__ = ("canvas",)

    def __init__(self):
        self.canvas = None

    def ready(self):
        return self.canvas is not None


def make_canvas(width, height, fill):
    if not capacity_ok(width, height):
        return None
    return Canvas(width, height, fill)


def snapshot(canvas):
    if canvas is None:
        return None
    return (canvas.w, canvas.h, list(canvas.cells))


def restore(snap):
    if snap is None:
        return None
    width, height, cells = snap
    canvas = Canvas(width, height, 0)
    canvas.cells = list(cells)
    return canvas


def row_counts(canvas):
    rows = []
    for y in range(canvas.h):
        total = 0
        base = y * canvas.w
        for x in range(canvas.w):
            if canvas.cells[base + x] == 1:
                total += 1
        rows.append(total)
    return rows


def count_value(canvas, value):
    total = 0
    for cell in canvas.cells:
        if cell == value:
            total += 1
    return total


def dims_text(canvas):
    return str(canvas.w) + " " + str(canvas.h)
