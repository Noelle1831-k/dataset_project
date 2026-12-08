"use strict";

// Stateful operations with validation gates and policy alert counters.

const {
  BLENDS, BRUSHES, LOW_OPACITY, HIGH_OPACITY, OVERSIZE_LIMIT,
  buildStroke, isLow, isHigh, isOversize,
} = require("./domain");
const {
  isIdentifier, decodeInt, decodeBounded, decodeChoice, splitKeyValue,
} = require("./lexer");

function createOperationEngine(registry, journal) {
  function prepare() {
    journal.capture(registry);
  }

  function add(args) {
    if (args.length !== 5) {
      return "ERR BAD_SYNTAX";
    }
    const [ident, brushToken, sizeToken, opacityToken, blendToken] = args;
    if (!isIdentifier(ident)) {
      return "ERR BAD_VALUE";
    }
    const brushResult = decodeChoice(brushToken, BRUSHES);
    if (brushResult.error) {
      return brushResult.error;
    }
    const sizeResult = decodeBounded(sizeToken, 1, 512);
    if (sizeResult.error) {
      return sizeResult.error;
    }
    const opacityResult = decodeBounded(opacityToken, 0, 10000);
    if (opacityResult.error) {
      return opacityResult.error;
    }
    const blendResult = decodeChoice(blendToken, BLENDS);
    if (blendResult.error) {
      return blendResult.error;
    }
    if (registry.contains(ident)) {
      return "ERR DUPLICATE";
    }
    const built = buildStroke(ident, brushResult.value, sizeResult.value,
      opacityResult.value, blendResult.value, 0);
    if (built.error) {
      return built.error;
    }
    prepare();
    registry.add(built.stroke);
    return `OK ADD id=${ident} total=${registry.count()}`;
  }

  function update(args) {
    if (args.length < 2 || args.length > 4) {
      return "ERR BAD_SYNTAX";
    }
    const ident = args[0];
    const current = registry.get(ident);
    if (current === null) {
      return "ERR NOT_FOUND";
    }
    const changes = {};
    const seen = new Set();
    for (const token of args.slice(1)) {
      const pair = splitKeyValue(token);
      if (pair === null) {
        return "ERR BAD_SYNTAX";
      }
      if (!["size", "opacity", "blend"].includes(pair.key) || seen.has(pair.key)) {
        return "ERR BAD_KEY";
      }
      let result;
      if (pair.key === "blend") {
        result = decodeChoice(pair.value, BLENDS);
      } else if (pair.key === "size") {
        result = decodeBounded(pair.value, 1, 512);
      } else {
        result = decodeBounded(pair.value, 0, 10000);
      }
      if (result.error) {
        return result.error;
      }
      seen.add(pair.key);
      changes[pair.key] = result.value;
    }
    prepare();
    if ("size" in changes) {
      current.size = changes.size;
    }
    if ("opacity" in changes) {
      current.opacity = changes.opacity;
    }
    if ("blend" in changes) {
      current.blend = changes.blend;
    }
    return `OK UPDATE id=${ident} changed=${seen.size}`;
  }

  function remove(args) {
    if (args.length !== 1) {
      return "ERR BAD_SYNTAX";
    }
    const ident = args[0];
    if (!registry.contains(ident)) {
      return "ERR NOT_FOUND";
    }
    prepare();
    registry.remove(ident);
    return `OK REMOVE id=${ident} total=${registry.count()}`;
  }

  function rollback(args) {
    if (args.length !== 1) {
      return "ERR BAD_SYNTAX";
    }
    const steps = decodeInt(args[0]);
    if (steps === null || steps < 0 || steps > 100000) {
      return "ERR BAD_VALUE";
    }
    const effective = journal.rollback(registry, steps);
    return `OK ROLLBACK steps=${effective} total=${registry.count()}`;
  }

  function alertCounts() {
    let low = 0;
    let high = 0;
    let oversize = 0;
    for (const row of registry.values()) {
      if (isLow(row.opacity)) {
        low += 1;
      }
      if (isHigh(row.opacity)) {
        high += 1;
      }
      if (isOversize(row.size)) {
        oversize += 1;
      }
    }
    return { low, high, oversize };
  }

  return { add, update, remove, rollback, alertCounts };
}

module.exports = { createOperationEngine };
