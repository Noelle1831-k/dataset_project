"use strict";

const fs = require("fs");
const { LEVEL_MIN, LEVEL_MAX, STEP_MAX, TOP_MIN, TOP_MAX } = require("./domain");
const { LexError, parseLine, decodeInt, requireParams, textParam, optionalInt } = require("./lexer");
const { createOperationEngine } = require("./ops");
const { filterEntries } = require("./search");
const { evaluateMetrics, renderEntry, renderFilter, renderReport } = require("./metrics");

function success(lines, stop) {
  return { ok: true, lines, stop: Boolean(stop) };
}

function failure(code) {
  return { ok: false, lines: ["ERR " + code], stop: false };
}

function handleFilter(engine, params) {
  requireParams(params, ["min", "max", "parity", "order", "top"], []);
  if (!engine.initialized) {
    return failure("STATE");
  }
  const minimum = optionalInt(params, "min", -999999, 999999, -999999);
  const maximum = optionalInt(params, "max", -999999, 999999, 999999);
  if (minimum > maximum) {
    return failure("BOUNDS");
  }
  const parity = textParam(params, "parity", ["any", "even", "odd"], "any");
  const order = textParam(params, "order", ["asc", "desc"], "asc");
  const top = optionalInt(params, "top", TOP_MIN, TOP_MAX, 0);
  const result = filterEntries(engine.registry.items, minimum, maximum, parity, order, top);
  const lines = result.entries.map(renderEntry);
  lines.push(renderFilter(result.entries.length, result.sum, result.top));
  return success(lines, false);
}

function handleReport(engine, params) {
  requireParams(params, ["detail"], []);
  if (!engine.initialized) {
    return failure("STATE");
  }
  const detail = optionalInt(params, "detail", 0, 1, 0);
  const stats = evaluateMetrics(engine.registry.values(), engine.target);
  const lines = [];
  if (detail === 1) {
    lines.push(...engine.registry.items.map(renderEntry));
  }
  const alert = engine.alertFor(stats.match, stats.count);
  lines.push(renderReport(stats, engine.target, engine.passes, engine.revision, alert));
  return success(lines, false);
}

function handle(engine, command, params) {
  if (command === "exit" || command === "quit") {
    requireParams(params, [], []);
    return success([], true);
  }
  if (command === "init") {
    requireParams(params, ["level", "mode"], ["level", "mode"]);
    const level = decodeInt(params.level, LEVEL_MIN, LEVEL_MAX);
    const mode = textParam(params, "mode", ["asc", "desc"]);
    const result = engine.init(level, mode);
    if (!result.ok) {
      return failure(result.code);
    }
    return success([`OK INIT level=${result.level} mode=${result.mode} target=${result.target}`], false);
  }
  if (command === "add") {
    requireParams(params, ["value"], ["value"]);
    const value = decodeInt(params.value, -9999, 9999);
    const result = engine.add(value);
    if (!result.ok) {
      return failure(result.code);
    }
    return success([`OK ADD id=${result.id} value=${result.value} count=${result.count}`], false);
  }
  if (command === "step") {
    requireParams(params, ["n"], []);
    const n = optionalInt(params, "n", 1, STEP_MAX, 1);
    const result = engine.step(n);
    if (!result.ok) {
      return failure(result.code);
    }
    return success([
      `OK STEP n=${result.n} pass=${result.passes} count=${result.count} match=${result.match} sum=${result.sum}`,
    ], false);
  }
  if (command === "undo") {
    requireParams(params, ["n"], []);
    const n = optionalInt(params, "n", 1, STEP_MAX, 1);
    const result = engine.undo(n);
    if (!result.ok) {
      return failure(result.code);
    }
    return success([
      `OK UNDO n=${result.n} count=${result.count} pass=${result.passes} revision=${result.revision}`,
    ], false);
  }
  if (command === "filter") {
    return handleFilter(engine, params);
  }
  if (command === "report") {
    return handleReport(engine, params);
  }
  return failure("SYNTAX");
}

function run() {
  const engine = createOperationEngine();
  const content = fs.readFileSync(0, "utf8");
  const rows = content.split(/\r?\n/);
  for (const raw of rows) {
    try {
      const parsed = parseLine(raw);
      if (parsed === null) {
        continue;
      }
      const result = handle(engine, parsed.command, parsed.params);
      for (const line of result.lines) {
        console.log(line);
      }
      if (result.stop) {
        break;
      }
    } catch (error) {
      const code = error instanceof LexError ? error.code : "BOUNDS";
      console.log("ERR " + code);
    }
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = run();
}

module.exports = { handle, handleFilter, handleReport, run };
