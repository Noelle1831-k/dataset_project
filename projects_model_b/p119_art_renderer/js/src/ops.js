"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const metrics = require("./metrics");

// Stateful operation layer; every mutation records one inverse journal entry.
function createEngine(registry, journal) {
  function failure(code) {
    return { code, lines: [] };
  }

  function create(args) {
    if (args.length !== 4) {
      return failure("E_ARGS");
    }
    const key = lexer.resolveId(args[0]);
    const cols = lexer.parseInteger(args[1], 1, domain.DIM_MAX);
    const rows = lexer.parseInteger(args[2], 1, domain.DIM_MAX);
    const palette = lexer.parseInteger(args[3], 0, domain.PALETTE_MOD - 1);
    if (key === null) {
      return failure("E_ID");
    }
    if (cols === null || rows === null || palette === null) {
      return failure("E_RANGE");
    }
    if (registry.find(key) !== null) {
      return failure("E_DUP");
    }
    const seq = registry.nextSeq();
    registry.add(domain.createLayer(key, cols, rows, palette, seq));
    journal.record("CREATE", key, []);
    return { code: null, lines: ["OK CREATE id=" + key + " seq=" + seq] };
  }

  function stroke(args) {
    if (args.length !== 3) {
      return failure("E_ARGS");
    }
    const key = lexer.resolveId(args[0]);
    const count = lexer.parseInteger(args[1], 1, domain.STROKE_MAX);
    const energy = lexer.parseInteger(args[2], 0, domain.INTENSITY_MAX);
    if (key === null) {
      return failure("E_ID");
    }
    if (count === null || energy === null) {
      return failure("E_RANGE");
    }
    const layer = registry.find(key);
    if (layer === null) {
      return failure("E_NOT_FOUND");
    }
    if (!domain.isLive(layer)) {
      return failure("E_STATE");
    }
    const saved = domain.snapshot(layer);
    layer.strokes += count;
    const gain = Math.floor((count * energy) / 1000);
    layer.intensity = Math.min(domain.INTENSITY_MAX, layer.intensity + gain);
    journal.record("STROKE", key, saved);
    return {
      code: null,
      lines: ["OK STROKE id=" + key + " strokes=" + layer.strokes + " intensity=" + layer.intensity],
    };
  }

  function applyFilter(args) {
    if (args.length !== 3) {
      return failure("E_ARGS");
    }
    const key = lexer.resolveId(args[0]);
    const kind = lexer.resolveKind(args[1]);
    const amount = lexer.parseInteger(args[2], 0, domain.INTENSITY_MAX);
    if (key === null) {
      return failure("E_ID");
    }
    if (kind === null) {
      return failure("E_SYNTAX");
    }
    if (amount === null) {
      return failure("E_RANGE");
    }
    const layer = registry.find(key);
    if (layer === null) {
      return failure("E_NOT_FOUND");
    }
    if (!domain.isLive(layer)) {
      return failure("E_STATE");
    }
    const saved = domain.snapshot(layer);
    const next = domain.applyFilter(layer, kind, amount);
    layer.intensity = next.intensity;
    layer.palette = next.palette;
    layer.filterTotal = next.filterTotal;
    layer.filterCount += 1;
    journal.record("FILTER", key, saved);
    return {
      code: null,
      lines: ["OK FILTER id=" + key + " kind=" + kind + " intensity=" + layer.intensity
        + " filters=" + layer.filterCount + " score=" + metrics.evaluateScore(layer)],
    };
  }

  function remove(args) {
    if (args.length !== 1) {
      return failure("E_ARGS");
    }
    const key = lexer.resolveId(args[0]);
    if (key === null) {
      return failure("E_ID");
    }
    const layer = registry.find(key);
    if (layer === null) {
      return failure("E_NOT_FOUND");
    }
    if (!domain.isLive(layer)) {
      return failure("E_STATE");
    }
    layer.status = domain.STATUS_ARCHIVED;
    journal.record("REMOVE", key, []);
    return {
      code: null,
      lines: ["OK REMOVE id=" + key + " archived=" + registry.liveCount()],
    };
  }

  function rollback(args) {
    if (args.length !== 1) {
      return failure("E_ARGS");
    }
    const steps = lexer.parseInteger(args[0], 1, domain.STROKE_MAX);
    if (steps === null) {
      return failure("E_RANGE");
    }
    if (journal.depth() === 0) {
      return failure("E_EMPTY");
    }
    const undone = journal.rollback(registry, steps);
    if (undone === null) {
      return failure("E_RANGE");
    }
    return {
      code: null,
      lines: ["OK ROLLBACK undone=" + undone + " live=" + registry.liveCount()],
    };
  }

  return { create, stroke, filter: applyFilter, remove, rollback };
}

module.exports = { createEngine };
