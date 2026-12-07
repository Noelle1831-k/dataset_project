"use strict";

const {
  decodeBucket,
  decodeHex,
  decodeProject,
  decodeUint,
} = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const {
  MAX_COLORS,
  MAX_PALETTE,
  MAX_WEIGHT,
  buildColor,
  swatchLabel,
} = require("./domain");
const { filterColors, topPalette } = require("./search");
const { evaluateMetrics, renderPalette, renderMetrics } = require("./metrics");

function failure(code) {
  return { ok: false, lines: ["ERR " + code], stop: false };
}

function success(lines) {
  return { ok: true, lines, stop: false };
}

function createOperationEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function createProject(args) {
    const projectId = decodeProject(args[0]);
    if (projectId === null) {
      return failure("BAD_ID");
    }
    if (registry.has(projectId)) {
      return failure("EXISTS");
    }
    if (registry.atCapacity()) {
      return failure("CAPACITY");
    }
    registry.create(projectId);
    journal.ensure(projectId);
    return success(["OK CREATE " + projectId]);
  }

  function addColor(args) {
    const projectId = decodeProject(args[0]);
    const hex = decodeHex(args[1]);
    const weight = decodeUint(args[2], 1, MAX_WEIGHT);
    if (projectId === null) {
      return failure("BAD_ID");
    }
    if (!registry.has(projectId)) {
      return failure("NOT_FOUND");
    }
    if (hex === null) {
      return failure("BAD_HEX");
    }
    if (weight === null) {
      return failure("BAD_WEIGHT");
    }
    if (registry.find(projectId, hex) !== null) {
      return failure("EXISTS");
    }
    if (registry.colors(projectId).length >= MAX_COLORS) {
      return failure("CAPACITY");
    }
    journal.push(projectId, registry.snapshot(projectId));
    registry.add(projectId, buildColor(hex, weight));
    return success([`OK ADD ${projectId} ${hex} ${weight}`]);
  }

  function updateColor(args) {
    const projectId = decodeProject(args[0]);
    const hex = decodeHex(args[1]);
    const weight = decodeUint(args[2], 1, MAX_WEIGHT);
    if (projectId === null) {
      return failure("BAD_ID");
    }
    if (!registry.has(projectId)) {
      return failure("NOT_FOUND");
    }
    if (hex === null) {
      return failure("BAD_HEX");
    }
    if (weight === null) {
      return failure("BAD_WEIGHT");
    }
    if (registry.find(projectId, hex) === null) {
      return failure("NOT_FOUND");
    }
    journal.push(projectId, registry.snapshot(projectId));
    registry.update(projectId, hex, weight);
    return success([`OK UPDATE ${projectId} ${hex} ${weight}`]);
  }

  function removeColor(args) {
    const projectId = decodeProject(args[0]);
    const hex = decodeHex(args[1]);
    if (projectId === null) {
      return failure("BAD_ID");
    }
    if (!registry.has(projectId)) {
      return failure("NOT_FOUND");
    }
    if (hex === null) {
      return failure("BAD_HEX");
    }
    if (registry.find(projectId, hex) === null) {
      return failure("NOT_FOUND");
    }
    journal.push(projectId, registry.snapshot(projectId));
    registry.remove(projectId, hex);
    return success([`OK REMOVE ${projectId} ${hex}`]);
  }

  function filterProject(args) {
    const projectId = decodeProject(args[0]);
    const minimum = decodeUint(args[1], 0, MAX_WEIGHT);
    const bucket = decodeBucket(args[2]);
    if (projectId === null) {
      return failure("BAD_ID");
    }
    if (!registry.has(projectId)) {
      return failure("NOT_FOUND");
    }
    if (minimum === null) {
      return failure("BAD_ARG");
    }
    if (bucket === null) {
      return failure("BAD_BUCKET");
    }
    const items = filterColors(registry.colors(projectId), minimum, bucket);
    const bucketText = bucket < 0 ? "*" : String(bucket);
    const body = items.length ? items.map(swatchLabel).join(",") : "-";
    return success([
      `FILTER ${projectId} ${items.length} ${bucketText} ${body}`,
    ]);
  }

  function paletteProject(args) {
    const projectId = decodeProject(args[0]);
    const count = decodeUint(args[1], 1, MAX_PALETTE);
    if (projectId === null) {
      return failure("BAD_ID");
    }
    if (!registry.has(projectId)) {
      return failure("NOT_FOUND");
    }
    if (count === null) {
      return failure("BAD_ARG");
    }
    const colors = registry.colors(projectId);
    const selected = topPalette(colors, count);
    return success([
      renderPalette(projectId, selected),
      renderMetrics(evaluateMetrics(colors)),
    ]);
  }

  function rollbackProject(args) {
    const projectId = decodeProject(args[0]);
    const steps = decodeUint(args[1], 0, 1000);
    if (projectId === null) {
      return failure("BAD_ID");
    }
    if (!registry.has(projectId)) {
      return failure("NOT_FOUND");
    }
    if (steps === null) {
      return failure("BAD_ARG");
    }
    let restored;
    let remaining;
    if (steps === 0) {
      restored = registry.snapshot(projectId);
      remaining = journal.depth(projectId);
    } else {
      const rewind = journal.rewind(projectId, steps);
      restored = rewind.target;
      remaining = rewind.remaining;
      registry.restore(projectId, restored);
    }
    return success([`ROLLBACK ${projectId} ${restored.length} ${remaining}`]);
  }

  function execute(command, args) {
    switch (command) {
      case "CREATE":
        return createProject(args);
      case "ADD":
        return addColor(args);
      case "UPDATE":
        return updateColor(args);
      case "REMOVE":
        return removeColor(args);
      case "FILTER":
        return filterProject(args);
      case "PALETTE":
        return paletteProject(args);
      case "ROLLBACK":
        return rollbackProject(args);
      case "EXIT":
      case "QUIT":
        return { ok: true, lines: [], stop: true };
      default:
        return failure("UNKNOWN");
    }
  }

  return { execute, registry, journal };
}

module.exports = { createOperationEngine, failure, success };
