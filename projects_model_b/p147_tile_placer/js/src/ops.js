"use strict";

const {
  LexError, allowOnly, decodeInt, requireKeys, inRange,
} = require("./lexer");
const { createPlacement, normalizeTile, placementPoints } = require("./domain");

function createOperations(registry, journal) {
  return {
    place(fields) {
      registry.ensureReady();
      allowOnly(fields, new Set(["player", "tile", "row", "col"]));
      requireKeys(fields, ["player", "tile", "row", "col"]);
      const player = decodeInt(fields, "player");
      const row = decodeInt(fields, "row");
      const col = decodeInt(fields, "col");
      inRange(player, 1, registry.playerCount);
      inRange(row, 0, registry.rows - 1);
      inRange(col, 0, registry.cols - 1);
      const tile = normalizeTile(fields.tile);
      if (player !== registry.turn) {
        throw new LexError("TURN");
      }
      if (registry.cell(row, col) !== null) {
        throw new LexError("OCCUPIED");
      }
      const adjacent = registry.adjacent(row, col);
      let horizontal = 1 + registry.runLength(row, col, 0, -1, tile);
      horizontal += registry.runLength(row, col, 0, 1, tile);
      let vertical = 1 + registry.runLength(row, col, -1, 0, tile);
      vertical += registry.runLength(row, col, 1, 0, tile);
      const points = placementPoints(tile, adjacent, horizontal, vertical);
      journal.record(registry, "PLACE", `player=${player}`);
      const placement = createPlacement(player, tile, row, col, points);
      registry.addPlacement(placement);
      registry.turn = (player % registry.playerCount) + 1;
      return {
        placement,
        points,
        score: registry.player(player).score,
        turn: registry.turn,
        filled: registry.filled(),
      };
    },

    remove(fields) {
      registry.ensureReady();
      allowOnly(fields, new Set(["row", "col"]));
      requireKeys(fields, ["row", "col"]);
      const row = decodeInt(fields, "row");
      const col = decodeInt(fields, "col");
      inRange(row, 0, registry.rows - 1);
      inRange(col, 0, registry.cols - 1);
      const placement = registry.cell(row, col);
      if (placement === null) {
        throw new LexError("EMPTY");
      }
      journal.record(registry, "REMOVE", `row=${row} col=${col}`);
      const removed = registry.dropPlacement(row, col);
      return {
        placement: removed,
        score: registry.player(removed.player).score,
        filled: registry.filled(),
      };
    },

    rollback(fields) {
      registry.ensureReady();
      allowOnly(fields, new Set(["steps"]));
      const steps = decodeInt(fields, "steps");
      if (steps < 0 || steps > journal.count()) {
        throw new LexError("RANGE");
      }
      const done = journal.rollback(registry, steps);
      return { steps: done, entries: journal.count() };
    },
  };
}

module.exports = { createOperations };
