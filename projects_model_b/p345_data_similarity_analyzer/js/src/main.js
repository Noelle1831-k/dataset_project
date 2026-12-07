"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const search = require("./search");
const metrics = require("./metrics");
const { tokenCsv } = require("./domain");
const { createOperationEngine } = require("./ops");

function fail(code) {
  return { lines: ["ERR " + code], stop: false };
}

function handle(engine, rawLine) {
  const parts = lexer.tokenize(rawLine);
  if (parts.length === 0) {
    return { lines: [], stop: false };
  }
  const command = lexer.commandName(parts[0]);
  if (command === "EXIT" || command === "QUIT") {
    return parts.length === 1 ? { lines: [], stop: true } : fail("BAD_ARG");
  }
  if (command === "REGISTER" || command === "UPDATE") {
    if (parts.length < 3 || !lexer.validName(parts[1], 16)) {
      return fail("BAD_ARG");
    }
    const result = command === "REGISTER"
      ? engine.applyRegister(parts[1], parts.slice(2))
      : engine.applyUpdate(parts[1], parts.slice(2));
    return result.error === null ? { lines: [result.line], stop: false } : fail(result.error);
  }
  if (command === "REMOVE") {
    if (parts.length !== 2 || !lexer.validName(parts[1], 16)) {
      return fail("BAD_ARG");
    }
    const result = engine.applyRemove(parts[1]);
    return result.error === null ? { lines: [result.line], stop: false } : fail(result.error);
  }
  if (command === "INSPECT") {
    if (parts.length !== 2 || !lexer.validName(parts[1], 16)) {
      return fail("BAD_ARG");
    }
    const dataset = engine.registry.get(parts[1]);
    if (dataset === undefined) {
      return fail("NOT_FOUND");
    }
    return { lines: [
      "INSPECT " + dataset.name + " n=" + dataset.tokens.length,
      "TOKENS " + tokenCsv(dataset),
    ], stop: false };
  }
  if (command === "COMPARE") {
    if (parts.length !== 4) {
      return fail("BAD_ARG");
    }
    const metric = lexer.normalizeMetric(parts[3]);
    if (metric === null) {
      return fail("BAD_ARG");
    }
    const score = search.compareDatasets(engine.registry, parts[1], parts[2], metric);
    if (score === null) {
      return fail("NOT_FOUND");
    }
    return { lines: ["COMPARE " + parts[1] + " " + parts[2] + " " + metric + " " + score],
      stop: false };
  }
  if (command === "MATRIX") {
    if (parts.length !== 2) {
      return fail("BAD_ARG");
    }
    const metric = lexer.normalizeMetric(parts[1]);
    if (metric === null) {
      return fail("BAD_ARG");
    }
    const matrix = search.matrixRows(engine.registry, metric);
    const lines = ["MATRIX " + metric + " n=" + matrix.ids.length];
    if (matrix.ids.length === 0) {
      lines.push("EMPTY");
    }
    for (const row of matrix.rows) {
      lines.push(row.name + " " + row.scores.join(" "));
    }
    return { lines, stop: false };
  }
  if (command === "LEADERBOARD") {
    if (parts.length !== 4) {
      return fail("BAD_ARG");
    }
    const metric = lexer.normalizeMetric(parts[2]);
    const limit = lexer.parseUInt(parts[3], 1, 32);
    if (metric === null || limit === null) {
      return fail("BAD_ARG");
    }
    const rows = search.leaderboard(engine.registry, parts[1], metric, limit);
    if (rows === null) {
      return fail("NOT_FOUND");
    }
    const lines = ["LEADERBOARD " + parts[1] + " " + metric + " k=" + limit];
    if (rows.length === 0) {
      lines.push("EMPTY");
    }
    rows.forEach((row, index) => lines.push((index + 1) + " " + row.name + " " + row.score));
    return { lines, stop: false };
  }
  if (command === "FILTER") {
    if (parts.length !== 5) {
      return fail("BAD_ARG");
    }
    const metric = lexer.normalizeMetric(parts[2]);
    const low = lexer.parseUInt(parts[3], 0, 10000);
    const high = lexer.parseUInt(parts[4], 0, 10000);
    if (metric === null || low === null || high === null || low > high) {
      return fail("BAD_ARG");
    }
    const rows = search.filterRange(engine.registry, parts[1], metric, low, high);
    if (rows === null) {
      return fail("NOT_FOUND");
    }
    const stats = metrics.summarize(rows.map((row) => row.score));
    const lines = ["FILTER " + parts[1] + " " + metric + " min=" + low + " max=" + high +
      " count=" + stats.count + " mean=" + stats.mean + " median=" + stats.median +
      " p90=" + stats.p90 + " outliers=" + stats.outliers];
    if (rows.length === 0) {
      lines.push("EMPTY");
    }
    for (const row of rows) {
      lines.push(row.name + " " + row.score);
    }
    return { lines, stop: false };
  }
  if (command === "ROLLBACK") {
    if (parts.length !== 2) {
      return fail("BAD_ARG");
    }
    const steps = lexer.parseUInt(parts[1], 0, 1000);
    if (steps === null) {
      return fail("BAD_ARG");
    }
    const result = engine.applyRollback(steps);
    return result.error === null ? { lines: [result.line], stop: false } : fail(result.error);
  }
  return fail("UNKNOWN");
}

function run() {
  const engine = createOperationEngine();
  const input = fs.readFileSync(0, "utf8");
  for (const rawLine of input.split(/\r?\n/)) {
    const result = handle(engine, rawLine);
    for (const line of result.lines) {
      console.log(line);
    }
    if (result.stop) {
      break;
    }
  }
}

if (require.main === module) {
  run();
}

module.exports = { handle, run };
