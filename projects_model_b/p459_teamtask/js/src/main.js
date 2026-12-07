"use strict";

const fs = require("fs");
const { STATUSES } = require("./domain");
const { tokenize, boundedInteger, validIdentifier } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { filterTasks, leaderboard } = require("./search");
const { evaluateDashboard, renderTask, renderDashboard, renderRank, renderCount } = require("./metrics");

function handle(tokens, engine, registry) {
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "EXIT" || command === "QUIT") {
    return { lines: args.length ? ["ERR ARGS"] : [], stop: args.length === 0 };
  }
  if (command === "CREATE") return { lines: engine.create(args), stop: false };
  if (command === "UPDATE") return { lines: engine.update(args), stop: false };
  if (command === "REMOVE") return { lines: engine.remove(args), stop: false };
  if (command === "ROLLBACK") return { lines: engine.rollback(args), stop: false };
  if (command === "FILTER") {
    if (args.length !== 2) return { lines: ["ERR ARGS"], stop: false };
    const status = args[0].toUpperCase();
    if (status !== "ANY" && !STATUSES.includes(status)) {
      return { lines: ["ERR STATUS"], stop: false };
    }
    const minimum = boundedInteger(args[1], 1, 5);
    if (minimum.error) return { lines: ["ERR " + minimum.error], stop: false };
    const rows = filterTasks(registry.allTasks(), status, minimum.value);
    return { lines: rows.map(renderTask).concat([renderCount(rows.length)]), stop: false };
  }
  if (command === "DASHBOARD") {
    if (args.length !== 1) return { lines: ["ERR ARGS"], stop: false };
    if (!validIdentifier(args[0])) return { lines: ["ERR NAME"], stop: false };
    const summary = evaluateDashboard(registry.allTasks(), args[0]);
    return { lines: [renderDashboard(summary)], stop: false };
  }
  if (command === "LEADERBOARD") {
    if (args.length !== 1) return { lines: ["ERR ARGS"], stop: false };
    const limit = boundedInteger(args[0], 1, 10);
    if (limit.error) return { lines: ["ERR " + limit.error], stop: false };
    const rows = leaderboard(registry.allTasks(), limit.value);
    return { lines: rows.map((row, index) => renderRank(index + 1, row))
      .concat([renderCount(rows.length)]), stop: false };
  }
  return { lines: ["ERR CMD"], stop: false };
}

function run(input) {
  const registry = createRegistry();
  const engine = createOperationEngine(registry, createJournal());
  for (const line of input.split(/\r?\n/)) {
    const tokens = tokenize(line);
    if (tokens.length === 0) continue;
    const result = handle(tokens, engine, registry);
    for (const output of result.lines) console.log(output);
    if (result.stop) break;
  }
}

run(fs.readFileSync(0, "utf8"));
module.exports = { handle, run };
