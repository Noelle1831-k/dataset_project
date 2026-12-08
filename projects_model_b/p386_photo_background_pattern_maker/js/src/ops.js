"use strict";

const {
  decodeId,
  decodeStyle,
  decodeShape,
  decodeColor,
  parseNumber,
} = require("./lexer");
const {
  createCanvas,
  createPattern,
  createShape,
  canvasScore,
} = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { filterByTone } = require("./search");
const { formatFilter, formatReport } = require("./metrics");

function fail(code) {
  return { ok: false, lines: ["ERR " + code], stop: false };
}

function pass(lines) {
  return { ok: true, lines, stop: false };
}

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function create(parts) {
    if (parts.length !== 5) {
      return fail("SYNTAX");
    }
    const ident = decodeId(parts[1]);
    if (ident === null) {
      return fail("BAD_ID");
    }
    const width = parseNumber(parts[2], 1, 4096);
    if (width.code !== null) {
      return fail(width.code);
    }
    const height = parseNumber(parts[3], 1, 4096);
    if (height.code !== null) {
      return fail(height.code);
    }
    const tone = parseNumber(parts[4], 0, 255);
    if (tone.code !== null) {
      return fail(tone.code);
    }
    if (registry.get(ident) !== undefined) {
      return fail("DUP_ID");
    }
    journal.record(registry);
    registry.add(createCanvas(ident, width.value, height.value, tone.value));
    return pass(["OK CREATED " + ident]);
  }

  function attachPattern(parts) {
    if (parts.length !== 6) {
      return fail("SYNTAX");
    }
    const ident = decodeId(parts[1]);
    if (ident === null) {
      return fail("BAD_ID");
    }
    const canvas = registry.get(ident);
    if (canvas === undefined) {
      return fail("NOT_FOUND");
    }
    const style = decodeStyle(parts[2]);
    if (style === null) {
      return fail("BAD_STYLE");
    }
    const scale = parseNumber(parts[3], 1, 16);
    if (scale.code !== null) {
      return fail(scale.code);
    }
    const opacity = parseNumber(parts[4], 0, 100);
    if (opacity.code !== null) {
      return fail(opacity.code);
    }
    const color = decodeColor(parts[5]);
    if (color === null) {
      return fail("BAD_COLOR");
    }
    journal.record(registry);
    canvas.pattern = createPattern(style, scale.value, opacity.value, color);
    return pass(["OK PATTERN " + ident]);
  }

  function addShape(parts) {
    if (parts.length !== 6) {
      return fail("SYNTAX");
    }
    const ident = decodeId(parts[1]);
    if (ident === null) {
      return fail("BAD_ID");
    }
    const canvas = registry.get(ident);
    if (canvas === undefined) {
      return fail("NOT_FOUND");
    }
    const kind = decodeShape(parts[2]);
    if (kind === null) {
      return fail("BAD_SHAPE");
    }
    const x = parseNumber(parts[3], 0, canvas.width - 1);
    if (x.code !== null) {
      return fail(x.code);
    }
    const y = parseNumber(parts[4], 0, canvas.height - 1);
    if (y.code !== null) {
      return fail(y.code);
    }
    const size = parseNumber(parts[5], 1, 64);
    if (size.code !== null) {
      return fail(size.code);
    }
    if (canvas.shapes.length >= 50) {
      return fail("LIMIT");
    }
    journal.record(registry);
    canvas.shapes.push(createShape(kind, x.value, y.value, size.value));
    return pass(["OK SHAPE " + ident + " " + canvas.shapes.length]);
  }

  function scan(parts) {
    if (parts.length !== 3) {
      return fail("SYNTAX");
    }
    const low = parseNumber(parts[1], 0, 255);
    if (low.code !== null) {
      return fail(low.code);
    }
    const high = parseNumber(parts[2], 0, 255);
    if (high.code !== null) {
      return fail(high.code);
    }
    if (low.value > high.value) {
      return fail("RANGE");
    }
    return pass(formatFilter(filterByTone(registry.all(), low.value, high.value)));
  }

  function inspect(parts) {
    if (parts.length !== 2) {
      return fail("SYNTAX");
    }
    const ident = decodeId(parts[1]);
    if (ident === null) {
      return fail("BAD_ID");
    }
    const canvas = registry.get(ident);
    if (canvas === undefined) {
      return fail("NOT_FOUND");
    }
    const lines = [
      "CANVAS " + ident + " " + canvas.width + " " + canvas.height + " " + canvas.tone,
    ];
    if (canvas.pattern === null) {
      lines.push("PATTERN none");
    } else {
      const p = canvas.pattern;
      lines.push("PATTERN " + p.style + " " + p.scale + " " + p.opacity + " " + p.color);
    }
    lines.push("SHAPES " + canvas.shapes.length);
    lines.push("SCORE " + canvasScore(canvas));
    return pass(lines);
  }

  function rollback(parts) {
    if (parts.length !== 2) {
      return fail("SYNTAX");
    }
    const steps = parseNumber(parts[1], 1, 100000);
    if (steps.code !== null) {
      return fail(steps.code);
    }
    if (journal.depth() === 0) {
      return fail("NO_HISTORY");
    }
    const applied = journal.rollback(registry, steps.value);
    return pass(["OK ROLLBACK " + applied]);
  }

  function report(parts) {
    if (parts.length !== 1) {
      return fail("SYNTAX");
    }
    return pass(formatReport(registry));
  }

  function handle(parts) {
    const name = parts[0];
    if (name === "CREATE") {
      return create(parts);
    }
    if (name === "PATTERN") {
      return attachPattern(parts);
    }
    if (name === "SHAPE") {
      return addShape(parts);
    }
    if (name === "FILTER") {
      return scan(parts);
    }
    if (name === "INSPECT") {
      return inspect(parts);
    }
    if (name === "ROLLBACK") {
      return rollback(parts);
    }
    if (name === "REPORT") {
      return report(parts);
    }
    if (name === "EXIT" || name === "QUIT") {
      if (parts.length !== 1) {
        return fail("SYNTAX");
      }
      return { ok: true, lines: [], stop: true };
    }
    return fail("SYNTAX");
  }

  return { handle, registry, journal };
}

module.exports = { createEngine };
