"use strict";

const fs = require("fs");

const lexer = require("./lexer");
const journal = require("./journal");
const metrics = require("./metrics");
const ops = require("./ops");
const registry = require("./registry");
const search = require("./search");

const TABLE = Object.freeze({
  ADD: ["id", "pri", "dur", "due", "tag"],
  UPDATE: ["id", "pri", "dur", "due", "tag"],
  REMOVE: ["id"],
  PLAN: ["budget"],
  FILTER: ["pri_min", "due_max", "tag"],
  REPORT: [],
  ROLLBACK: ["steps"],
});

function handle(engine, calculator, cmd, tokens) {
  if (cmd === "EXIT" || cmd === "QUIT") {
    return { lines: [], stop: true };
  }
  if (!Object.prototype.hasOwnProperty.call(TABLE, cmd)) {
    return { lines: [metrics.renderError("UNKNOWN", cmd)], stop: false };
  }
  if (cmd === "REPORT") {
    if (tokens.length > 0) {
      return { lines: [metrics.renderError("BAD_ARG", "argc " + cmd)], stop: false };
    }
    return {
      lines: calculator.reportLines(engine.registry.allTasks()),
      stop: false,
    };
  }
  const parsed = lexer.parsePairs(tokens, TABLE[cmd]);
  if (parsed.values === null) {
    return { lines: [metrics.renderError("BAD_ARG", parsed.error)], stop: false };
  }
  if (cmd === "FILTER") {
    const decoded = search.decodeFilter(parsed.values);
    if (decoded.preds === null) {
      return { lines: [metrics.renderError("BAD_ARG", decoded.error)], stop: false };
    }
    const hits = search.filterTasks(engine.registry.allTasks(), decoded.preds);
    return { lines: search.renderFilter(hits), stop: false };
  }
  const handler = {
    ADD: engine.add,
    UPDATE: engine.update,
    REMOVE: engine.remove,
    PLAN: engine.plan,
    ROLLBACK: engine.rollback,
  }[cmd];
  const result = handler(parsed.values);
  if (!result.ok) {
    return { lines: [metrics.renderError(result.code, "")], stop: false };
  }
  return { lines: result.lines, stop: false };
}

function run(text) {
  const engine = ops.createEngine(registry.createRegistry(), journal.createJournal());
  const calculator = metrics.evaluateMetrics();
  const lines = text.split("\n");
  const out = [];
  for (let index = 0; index < lines.length; index += 1) {
    const tokens = lexer.splitTokens(lines[index]);
    if (tokens.length === 0) {
      continue;
    }
    const split = lexer.splitCommand(tokens);
    const result = handle(engine, calculator, split.cmd, split.args);
    out.push(...result.lines);
    if (result.stop) {
      break;
    }
  }
  return out;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  for (const line of run(input)) {
    console.log(line);
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { TABLE, handle, run, main };
