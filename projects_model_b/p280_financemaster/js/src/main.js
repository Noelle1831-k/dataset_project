"use strict";

const fs = require("fs");

const { argText, argInt, parseIntStrict, parseArgs, splitLine } = require("./lexer");
const { kindOf } = require("./domain");
const { createEngine } = require("./ops");
const { runQuery } = require("./search");
const { createMetrics, fmtAct, fmtErr, fmtInit, fmtQuery, fmtReport,
  fmtStats, fmtStep, fmtUndo } = require("./metrics");

const SORT_MODES = ["id", "amount", "top"];
const STATUS_MODES = ["ok", "void", "all"];

function optionalInt(params, name, fallback) {
  if (!(name in params)) {
    return { value: fallback, error: "" };
  }
  const parsed = parseIntStrict(params[name]);
  if (parsed === null) {
    return { value: 0, error: "SYNTAX" };
  }
  return { value: parsed, error: "" };
}

function cmdInit(engine, params) {
  const values = [];
  for (const name of ["cash", "revenue", "opex"]) {
    if (!(name in params)) {
      return { lines: [fmtErr("MISSING_ARG")], stop: false };
    }
    const decoded = argInt(params, name);
    if (!decoded.ok) {
      return { lines: [fmtErr("SYNTAX")], stop: false };
    }
    values.push(decoded.value);
  }
  const result = engine.init(values[0], values[1], values[2]);
  if (!result.ok) {
    return { lines: [fmtErr(result.code)], stop: false };
  }
  return { lines: [fmtInit(result.payload)], stop: false };
}

function cmdAct(engine, params) {
  if (!("kind" in params) || !("amount" in params)) {
    return { lines: [fmtErr("MISSING_ARG")], stop: false };
  }
  const decoded = argInt(params, "amount");
  if (!decoded.ok) {
    return { lines: [fmtErr("SYNTAX")], stop: false };
  }
  const result = engine.act(argText(params, "kind"), decoded.value);
  if (!result.ok) {
    return { lines: [fmtErr(result.code)], stop: false };
  }
  return { lines: [fmtAct(result.payload)], stop: false };
}

function cmdStep(engine, params) {
  const depth = optionalInt(params, "n", 1);
  if (depth.error) {
    return { lines: [fmtErr(depth.error)], stop: false };
  }
  const result = engine.step(depth.value);
  if (!result.ok) {
    return { lines: [fmtErr(result.code)], stop: false };
  }
  return { lines: [fmtStep(result.payload)], stop: false };
}

function cmdUndo(engine, params) {
  const depth = optionalInt(params, "n", 1);
  if (depth.error) {
    return { lines: [fmtErr(depth.error)], stop: false };
  }
  const result = engine.undo(depth.value);
  if (!result.ok) {
    return { lines: [fmtErr(result.code)], stop: false };
  }
  return { lines: [fmtUndo(result.payload)], stop: false };
}

function cmdQuery(engine, params) {
  const kind = argText(params, "kind").toUpperCase();
  if (kind !== "" && kindOf(kind) === null) {
    return { lines: [fmtErr("UNKNOWN_KIND")], stop: false };
  }
  const low = optionalInt(params, "min", null);
  if (low.error) {
    return { lines: [fmtErr(low.error)], stop: false };
  }
  const high = optionalInt(params, "max", null);
  if (high.error) {
    return { lines: [fmtErr(high.error)], stop: false };
  }
  const limit = optionalInt(params, "limit", 0);
  if (limit.error) {
    return { lines: [fmtErr(limit.error)], stop: false };
  }
  if (limit.value < 0 || limit.value > 1000) {
    return { lines: [fmtErr("RANGE")], stop: false };
  }
  const mode = argText(params, "sort") || "id";
  if (SORT_MODES.indexOf(mode) < 0) {
    return { lines: [fmtErr("SYNTAX")], stop: false };
  }
  const status = argText(params, "status") || "all";
  if (STATUS_MODES.indexOf(status) < 0) {
    return { lines: [fmtErr("SYNTAX")], stop: false };
  }
  const options = { kind, low: low.value, high: high.value, status };
  const result = runQuery(engine.registry.items, options, mode, limit.value);
  return { lines: fmtQuery(result.rows, result.count), stop: false };
}

function cmdStats(engine) {
  const packet = createMetrics(engine.registry).snapshot();
  return { lines: [fmtStats(packet)], stop: false };
}

function cmdReport(engine) {
  const result = engine.report();
  if (!result.ok) {
    return { lines: [fmtErr(result.code)], stop: false };
  }
  return { lines: fmtReport(result.payload), stop: false };
}

function handle(engine, tokens) {
  const parsed = parseArgs(tokens);
  if (parsed.command === "") {
    return { lines: [fmtErr("SYNTAX")], stop: false };
  }
  if (parsed.command === "EXIT" || parsed.command === "QUIT") {
    return { lines: [], stop: true };
  }
  if (parsed.command === "INIT") {
    return cmdInit(engine, parsed.params);
  }
  if (!engine.ready()) {
    return { lines: [fmtErr("NOT_INIT")], stop: false };
  }
  if (parsed.command === "ACT") {
    return cmdAct(engine, parsed.params);
  }
  if (parsed.command === "STEP") {
    return cmdStep(engine, parsed.params);
  }
  if (parsed.command === "UNDO") {
    return cmdUndo(engine, parsed.params);
  }
  if (parsed.command === "QUERY") {
    return cmdQuery(engine, parsed.params);
  }
  if (parsed.command === "STATS") {
    return cmdStats(engine);
  }
  if (parsed.command === "REPORT") {
    return cmdReport(engine);
  }
  return { lines: [fmtErr("UNKNOWN_CMD")], stop: false };
}

function main() {
  const engine = createEngine();
  const input = fs.readFileSync(0, "utf8");
  const output = [];
  for (const line of input.split("\n")) {
    const tokens = splitLine(line);
    if (tokens.length === 0) {
      continue;
    }
    let result;
    try {
      result = handle(engine, tokens);
    } catch (err) {
      result = { lines: [fmtErr("SYNTAX")], stop: false };
    }
    for (const row of result.lines) {
      output.push(row);
    }
    if (result.stop) {
      break;
    }
  }
  if (output.length > 0) {
    process.stdout.write(`${output.join("\n")}\n`);
  }
  return 0;
}

process.exitCode = main();
