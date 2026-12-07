"""Indexed tile repository with player aggregates and snapshots."""

from domain import Placement, PlayerState, player_default


class Registry:
    """Board storage keyed by coordinates plus per-player totals."""

    def __init__(self):
        self.initialized = False
        self.rows = 0
        self.cols = 0
        self.player_count = 0
        self.target = 0
        self.turn = 1
        self.cells = {}
        self.players = {}
        self.placements = 0
        self.removals = 0
        self.rollbacks = 0
        self.tile_counts = {}

    def initialize(self, rows, cols, players, target):
        """Reset all indexed state for a fresh table."""
        self.initialized = True
        self.rows = rows
        self.cols = cols
        self.player_count = players
        self.target = target
        self.turn = 1
        self.cells = {}
        self.players = {pid: player_default(pid) for pid in range(1, players + 1)}
        self.placements = 0
        self.removals = 0
        self.rollbacks = 0
        self.tile_counts = {}

    def ensure_ready(self):
        """Guard commands that require an initialized board."""
        if not self.initialized:
            raise ValueError("NOINIT")

    def player(self, pid):
        """Look up a player aggregate by identifier."""
        return self.players.get(pid)

    def cell(self, row, col):
        """Return the placement at a coordinate or None when empty."""
        return self.cells.get((row, col))

    def filled(self):
        """Count occupied board coordinates."""
        return len(self.cells)

    def adjacent(self, row, col):
        """Collect occupied orthogonal neighbours in stable order."""
        found = []
        for dr, dc in ((-1, 0), (0, 1), (1, 0), (0, -1)):
            item = self.cell(row + dr, col + dc)
            if item is not None:
                found.append(item)
        return found

    def run_length(self, row, col, dr, dc, tile):
        """Measure a matching run through a still-empty centre in one direction."""
        total = 0
        cur_row, cur_col = row + dr, col + dc
        while 0 <= cur_row < self.rows and 0 <= cur_col < self.cols:
            item = self.cell(cur_row, cur_col)
            if item is None or item.tile != tile:
                break
            total += 1
            cur_row += dr
            cur_col += dc
        return total

    def add_placement(self, placement):
        """Commit a scored placement and update all derived aggregates."""
        self.cells[(placement.row, placement.col)] = placement
        state = self.players[placement.player]
        state.score += placement.points
        state.placements += 1
        state.best = max(state.best, placement.points)
        state.tiles[placement.tile] = state.tiles.get(placement.tile, 0) + 1
        self.placements += 1
        self.tile_counts[placement.tile] = self.tile_counts.get(placement.tile, 0) + 1

    def drop_placement(self, row, col):
        """Remove and return one cell, reversing its owner aggregates."""
        placement = self.cells.pop((row, col))
        state = self.players[placement.player]
        state.score -= placement.points
        state.placements -= 1
        state.tiles[placement.tile] -= 1
        if state.tiles[placement.tile] == 0:
            del state.tiles[placement.tile]
        self.removals += 1
        self.tile_counts[placement.tile] -= 1
        if self.tile_counts[placement.tile] == 0:
            del self.tile_counts[placement.tile]
        return placement

    def snapshot(self):
        """Capture an independent state image for journal replay."""
        players = {}
        for pid, state in self.players.items():
            players[pid] = PlayerState(
                state.pid, state.score, state.placements, state.best, dict(state.tiles)
            )
        return {
            "cells": dict(self.cells),
            "players": players,
            "placements": self.placements,
            "removals": self.removals,
            "rollbacks": self.rollbacks,
            "turn": self.turn,
            "tile_counts": dict(self.tile_counts),
        }

    def restore(self, image):
        """Restore the exact scalar and indexed state from a snapshot."""
        self.cells = dict(image["cells"])
        self.players = image["players"]
        self.placements = image["placements"]
        self.removals = image["removals"]
        self.rollbacks = image["rollbacks"]
        self.turn = image["turn"]
        self.tile_counts = dict(image["tile_counts"])
