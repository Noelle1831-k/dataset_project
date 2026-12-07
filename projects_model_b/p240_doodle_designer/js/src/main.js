"use strict";

const fs = require("fs");
const { MAX_DIM, MAX_Z, validId } = require("./domain");
const { createJournal } = require("./journal");
const { LexError, parseLine, requireFields, intField, textField, rejectExtra } = require("./lexer");
const { evaluateMetrics } = require("./metrics");
const { OpsError, createEngine } = require("./ops");
const { createRegistry } = require("./registry");
const search = require("./search");

function layerId(fields) {
  const value = textField(fields, "id");
  if (!validId(value)) throw new LexError("ARG");
  return value;
}

function handleLine(engine, journal, command, fields) {
  if (command === "EXIT" || command === "QUIT") {
    if (Object.keys(fields).length > 0) throw new LexError("SYNTAX");
    return { ok: true, lines: [], stop: true };
  }
  if (command === "CREATE") {
    requireFields(fields, ["id", "w", "h"]);
    rejectExtra(fields, ["id", "w", "h"]);
    return { ok: true, stop: false,
      lines: [engine.create(layerId(fields), intField(fields, "w", 1, MAX_DIM),
        intField(fields, "h", 1, MAX_DIM))] };
  }
  if (command === "STROKE") {
    requireFields(fields, ["id", "x", "y", "size", "opacity"]);
    rejectExtra(fields, ["id", "x", "y", "size", "opacity"]);
    return { ok: true, stop: false,
      lines: [engine.stroke(layerId(fields), intField(fields, "x", 0, 255),
        intField(fields, "y", 0, 255), intField(fields, "size", 1, 31),
        intField(fields, "opacity", 0, 100))] };
  }
  if (command === "ERASE") {
    requireFields(fields, ["id", "x", "y", "size"]);
    rejectExtra(fields, ["id", "x", "y", "size"]);
    return { ok: true, stop: false,
      lines: [engine.erase(layerId(fields), intField(fields, "x", 0, 255),
        intField(fields, "y", 0, 255), intField(fields, "size", 1, 31))] };
  }
  if (command === "REORDER") {
    requireFields(fields, ["id", "z"]);
    rejectExtra(fields, ["id", "z"]);
    return { ok: true, stop: false,
      lines: [engine.reorder(layerId(fields), intField(fields, "z", 0, MAX_Z))] };
  }
  if (command === "FILTER") {
    rejectExtra(fields, ["id", "min", "max", "z", "sort", "order", "limit"]);
    const minimum = "min" in fields ? intField(fields, "min", 0, 1000000000) : 0;
    const maximum = "max" in fields ? intField(fields, "max", 0, 1000000000) : 1000000000;
    const zValue = "z" in fields ? intField(fields, "z", 0, MAX_Z) : null;
    const idValue = "id" in fields ? layerId(fields) : null;
    const sortKey = fields.sort || "id";
    const order = fields.order || "asc";
    if (!["id", "z", "coverage"].includes(sortKey) || !["asc", "desc"].includes(order)) {
      throw new LexError("ARG");
    }
    const limit = "limit" in fields ? intField(fields, "limit", 1, 50) : 50;
    return { ok: true, stop: false,
      lines: search.filterLayers(engine.registry, minimum, maximum, zValue, idValue,
        sortKey, order === "desc", limit) };
  }
  if (command === "REPORT") {
    rejectExtra(fields, ["top"]);
    const topCount = "top" in fields ? intField(fields, "top", 1, 10) : 3;
    return { ok: true, stop: false, lines: evaluateMetrics(engine.registry).render(topCount) };
  }
  if (command === "ROLLBACK") {
    requireFields(fields, ["steps"]);
    rejectExtra(fields, ["steps"]);
    const replayed = journal.rollback(engine.registry, intField(fields, "steps", 1, 64));
    if (replayed === null) throw new OpsError("EMPTY");
    return { ok: true, stop: false,
      lines: ["OK ROLLBACK steps=" + replayed + " layers=" + engine.registry.count()] };
  }
  throw new LexError("SYNTAX");
}

function main() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split(/\r?\n/)) {
    try {
      const parsed = parseLine(raw);
      if (parsed === null) continue;
      const result = handleLine(engine, journal, parsed.command, parsed.fields);
      if (result.lines.length > 0) process.stdout.write(result.lines.join("\n") + "\n");
      if (result.stop) break;
    } catch (error) {
      const code = error && error.code ? error.code : "SYNTAX";
      process.stdout.write("ERR " + code + "\n");
    }
  }
}

main();
