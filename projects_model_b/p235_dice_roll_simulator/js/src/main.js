"use strict";

const fs = require("fs");
const { collect, rejectKeys, tokenize } = require("./lexer");
const { computeStats, formatStats } = require("./metrics");
const { createEngine } = require("./ops");
const { filterBySum, leaderboard } = require("./search");

const REPORT_SPEC = { k: [1, 10], min: [0, 10000] };

function renderStats(engine, args) {
  if (!engine.isReady()) {
    return ["ERR STATE"];
  }
  const error = rejectKeys(args, []);
  if (error) {
    return [error];
  }
  const registry = engine.getRegistry();
  if (registry.size() === 0) {
    return ["ERR EMPTY"];
  }
  return [formatStats(computeStats(registry.sums()))];
}

function renderReport(engine, args) {
  if (!engine.isReady()) {
    return ["ERR STATE"];
  }
  const parsed = collect(args, REPORT_SPEC, { k: 3, min: 0 });
  if (parsed.error) {
    return [parsed.error];
  }
  const records = filterBySum(engine.getRegistry().allRolls(), parsed.values.min, 10000);
  if (records.length === 0) {
    return ["ERR EMPTY"];
  }
  return leaderboard(records, parsed.values.k);
}

function dispatch(engine, command) {
  const cmd = command.cmd;
  const args = command.args;
  if (cmd === "EXIT" || cmd === "QUIT") {
    if (args.length > 0) {
      return { lines: ["ERR ARG"], stop: false };
    }
    return { lines: ["BYE"], stop: true };
  }
  if (cmd === "STATS") {
    return { lines: renderStats(engine, args), stop: false };
  }
  if (cmd === "REPORT") {
    return { lines: renderReport(engine, args), stop: false };
  }
  let result;
  if (cmd === "INIT") {
    result = engine.init(args);
  } else if (cmd === "ROLL") {
    result = engine.roll(args);
  } else if (cmd === "EVAL") {
    result = engine.evaluate(args);
  } else if (cmd === "UNDO") {
    result = engine.undo(args);
  } else {
    return { lines: ["ERR SYNTAX"], stop: false };
  }
  return { lines: result.error ? [result.error] : result.lines, stop: false };
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const engine = createEngine();
  const output = [];
  for (const raw of data.split("\n")) {
    if (raw.trim().length === 0) {
      continue;
    }
    const command = tokenize(raw);
    if (command.error) {
      output.push(command.error);
      continue;
    }
    const result = dispatch(engine, command);
    for (const line of result.lines) {
      output.push(line);
    }
    if (result.stop) {
      break;
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

main();
