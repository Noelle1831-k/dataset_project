"""Stateful puzzle operations: placement, twisting, removal and scoring."""

import domain
import metrics
from journal import JournalLog
from registry import Registry


class OperationEngine:
    """Mutable game state guarded by domain validation and a snapshot log."""

    def __init__(self):
        self.initialized = False
        self.rows = 0
        self.cols = 0
        self.mask = []
        self.registry = Registry()
        self.journal = JournalLog()
        self.turn = 0

    def snapshot(self):
        return {
            "rows": self.rows,
            "cols": self.cols,
            "mask": [row[:] for row in self.mask],
            "shapes": {key: dict(value, cells=list(value["cells"]))
                       for key, value in self.registry.shapes.items()},
            "turn": self.turn,
        }

    def restore(self, snap):
        self.rows = snap["rows"]
        self.cols = snap["cols"]
        self.mask = [row[:] for row in snap["mask"]]
        self.registry.shapes = {
            key: dict(value, cells=list(value["cells"]))
            for key, value in snap["shapes"].items()
        }
        self.turn = snap["turn"]
        self.initialized = True

    def initialize(self, rows, cols, mask):
        self.initialized = True
        self.rows = rows
        self.cols = cols
        self.mask = mask
        self.registry.clear()
        self.journal.clear()
        self.turn = 0
        return "OK INIT rows=%d cols=%d target=%d" % (
            rows, cols, domain.target_count(mask))

    def place(self, piece_id, kind, rot, flip, x, y):
        if kind not in domain.SHAPE_KINDS:
            return "ERR KIND"
        cells = domain.shape_cells(kind, rot, flip, x, y)
        if not domain.cells_in_bounds(cells, self.rows, self.cols):
            return "ERR BOUNDS"
        if self.registry.find(piece_id) is not None:
            return "ERR DUP_ID"
        if self.registry.collides(cells):
            return "ERR COLLISION"
        self.journal.record(self.snapshot())
        shape = {"id": piece_id, "kind": kind, "rot": rot, "flip": flip,
                 "x": x, "y": y, "cells": cells, "n": len(cells)}
        self.registry.add(shape)
        self.turn += 1
        return "OK PLACE id=%s cells=%d used=%d turn=%d" % (
            piece_id, len(cells), self.registry.used_cells(), self.turn)

    def twist(self, piece_id, rot, flip):
        shape = self.registry.find(piece_id)
        if shape is None:
            return "ERR NOT_FOUND"
        if rot is None:
            rot = shape["rot"]
        if flip is None:
            flip = shape["flip"]
        cells = domain.shape_cells(shape["kind"], rot, flip, shape["x"], shape["y"])
        if not domain.cells_in_bounds(cells, self.rows, self.cols):
            return "ERR BOUNDS"
        if self.registry.collides(cells, ignore_id=piece_id):
            return "ERR COLLISION"
        self.journal.record(self.snapshot())
        shape["rot"] = rot
        shape["flip"] = flip
        shape["cells"] = cells
        shape["n"] = len(cells)
        self.turn += 1
        return "OK TWIST id=%s rot=%d flip=%d cells=%d used=%d turn=%d" % (
            piece_id, rot, flip, len(cells), self.registry.used_cells(), self.turn)

    def remove(self, piece_id):
        shape = self.registry.find(piece_id)
        if shape is None:
            return "ERR NOT_FOUND"
        self.journal.record(self.snapshot())
        self.registry.remove(piece_id)
        self.turn += 1
        return "OK REMOVE id=%s freed=%d placed=%d turn=%d" % (
            piece_id, shape["n"], self.registry.count(), self.turn)

    def evaluate(self):
        return metrics.evaluate(self.mask, self.registry.sorted_shapes(),
                                self.registry.count())

    def undo(self, steps):
        batch = self.journal.rollback(steps)
        if batch is None:
            return "ERR EMPTY"
        self.restore(batch["state"])
        return "OK UNDO applied=%d turn=%d placed=%d" % (
            batch["applied"], self.turn, self.registry.count())

    def state_lines(self):
        return metrics.render_state(self.rows, self.cols, self.mask,
                                    self.registry.sorted_shapes(), self.turn,
                                    self.journal.depth())
