"use strict";

const { createTile, parseKind, tileCost, tileScore } = require("./domain");
const { decodeUint, requireId } = require("./lexer");

class EngineError extends Error {
  constructor(line) {
    super(line);
    this.line = line;
  }
}

function createEngine(registry, journal) {
  return {
    registry,
    journal,

    ensureActive() {
      if (!registry.active) {
        throw new EngineError("ERR STATE");
      }
    },

    init(fields) {
      const width = decodeUint(fields.width, "width", 1, 50);
      const height = decodeUint(fields.height, "height", 1, 50);
      const budget = decodeUint(fields.budget, "budget", 1, 9999);
      registry.reset(width, height, budget);
      journal.clear();
      return [`OK INIT width=${width} height=${height} budget=${budget}`];
    },

    place(fields) {
      this.ensureActive();
      const tileId = requireId(fields, "id");
      const kind = parseKind(fields.kind);
      if (kind === undefined) {
        throw new EngineError(`ERR KIND K=${fields.kind}`);
      }
      const x = decodeUint(fields.x, "x");
      const y = decodeUint(fields.y, "y");
      const value = decodeUint(fields.value, "value", 0, 1000);
      const risk = decodeUint(fields.risk, "risk", 0, 100);
      if (x >= registry.width || y >= registry.height) {
        throw new EngineError(`ERR BOUNDS id=${tileId}`);
      }
      if (registry.get(tileId) !== undefined) {
        throw new EngineError(`ERR DUP id=${tileId}`);
      }
      for (const other of Object.values(registry.tiles)) {
        if (other.x === x && other.y === y) {
          throw new EngineError(`ERR OCCUPIED x=${x} y=${y}`);
        }
      }
      const tile = createTile(tileId, kind, x, y, value, risk);
      const cost = tileCost(tile);
      if (cost > registry.remaining()) {
        throw new EngineError(
          `ERR BUDGET needed=${cost} remaining=${registry.remaining()}`);
      }
      journal.push(registry);
      registry.add(tile);
      return [`OK PLACE id=${tileId} cost=${cost} score=${tileScore(tile, 0)}`];
    },

    link(fields) {
      this.ensureActive();
      const first = requireId(fields, "from");
      const second = requireId(fields, "to");
      if (first === second) {
        throw new EngineError("ERR ARG field=to");
      }
      for (const tileId of [first, second]) {
        if (registry.get(tileId) === undefined) {
          throw new EngineError(`ERR NOT_FOUND id=${tileId}`);
        }
      }
      const one = registry.get(first);
      const two = registry.get(second);
      const distance = Math.abs(one.x - two.x) + Math.abs(one.y - two.y);
      if (distance > 3) {
        throw new EngineError(`ERR RANGE distance=${distance}`);
      }
      if (registry.hasLink(first, second)) {
        throw new EngineError(`ERR LINKED from=${first} to=${second}`);
      }
      journal.push(registry);
      registry.link(first, second);
      return [`OK LINK from=${first} to=${second} links=${registry.links.size}`];
    },

    remove(fields) {
      this.ensureActive();
      const tileId = requireId(fields, "id");
      if (registry.get(tileId) === undefined) {
        throw new EngineError(`ERR NOT_FOUND id=${tileId}`);
      }
      journal.push(registry);
      const result = registry.remove(tileId);
      return [`OK REMOVE id=${tileId} freed=${result.cost}` +
        ` links_removed=${result.removed}`];
    },

    rollback(fields) {
      this.ensureActive();
      const raw = fields.steps === undefined ? "1" : fields.steps;
      const steps = decodeUint(raw, "steps", 1, 20);
      if (journal.size() === 0) {
        throw new EngineError("ERR EMPTY");
      }
      const actual = journal.rollback(registry, steps);
      return [`OK ROLLBACK steps=${actual} cells=${Object.keys(registry.tiles).length}`];
    },
  };
}

module.exports = { EngineError, createEngine };
