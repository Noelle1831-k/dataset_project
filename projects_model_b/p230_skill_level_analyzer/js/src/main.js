"use strict";

// stdin->stdout router assembled from the seven domain modules.
const fs = require("fs");
const { parseLine } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { evaluateQuery, evaluateLeaderboard } = require("./search");
const { evaluateMetrics } = require("./metrics");

function route(runtime, line) {
  const parsed = parseLine(line);
  if (parsed === null) return { lines: [], stop: false };
  if (parsed.error !== null) {
    return { lines: [`ERR ${parsed.error}`], stop: false };
  }
  const values = parsed.values;
  const command = parsed.command;
  if (command === "EXIT" || command === "QUIT") {
    if (Object.keys(values).length > 0) {
      return { lines: ["ERR ARG"], stop: false };
    }
    return { lines: [], stop: true };
  }
  const handlers = {
    REGISTER: () => runtime.ops.register(values),
    UPDATE: () => runtime.ops.update(values),
    REMOVE: () => runtime.ops.remove(values),
    ROLLBACK: () => runtime.ops.rollback(values),
    QUERY: () => evaluateQuery(runtime.registry, values),
    LEADERBOARD: () => evaluateLeaderboard(runtime.registry, values),
    REPORT: () => Object.keys(values).length === 0
      ? evaluateMetrics(runtime.registry) : ["ERR ARG"],
  };
  if (!Object.prototype.hasOwnProperty.call(handlers, command)) {
    return { lines: ["ERR UNKNOWN"], stop: false };
  }
  return { lines: handlers[command](), stop: false };
}

function run() {
  const registry = createRegistry();
  const journal = createJournal();
  const ops = createOperations(registry, journal);
  const runtime = { registry, journal, ops };
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  const output = [];
  let index = 0;
  while (index < lines.length) {
    const result = route(runtime, lines[index]);
    for (const line of result.lines) output.push(line);
    if (result.stop) break;
    index += 1;
  }
  if (output.length > 0) process.stdout.write(`${output.join("\n")}\n`);
  process.exitCode = 0;
}

run();
