"use strict";

const fs = require("fs");
const journal = require("./journal");
const lexer = require("./lexer");
const metrics = require("./metrics");
const ops = require("./ops");
const registry = require("./registry");
const search = require("./search");

function dispatch(tokens, engine) {
  const command = tokens[0].toUpperCase();
  if (command === "EXIT" || command === "QUIT") return { lines: [], stop: true };
  if (command === "REGISTER") return { lines: engine.register(tokens), stop: false };
  if (command === "AUDIT") return { lines: engine.audit(tokens), stop: false };
  if (command === "REMOVE") return { lines: engine.remove(tokens), stop: false };
  if (command === "ROLLBACK") return { lines: engine.rollback(tokens), stop: false };
  if (command === "FILTER") return { lines: search.handleFilter(engine.registry, tokens), stop: false };
  if (command === "LEADERBOARD") return { lines: search.handleLeaderboard(engine.registry, tokens), stop: false };
  if (command === "REPORT") return { lines: metrics.handleReport(engine.registry, tokens), stop: false };
  return { lines: ["ERR UNKNOWN_COMMAND"], stop: false };
}

function main() {
  const repo = registry.createRegistry();
  const log = journal.createJournal();
  const operations = ops.createOperations(repo, log);
  const engine = { registry: repo, ...operations };
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split("\n")) {
    const tokens = lexer.tokenize(raw);
    if (tokens.length === 0) continue;
    const result = dispatch(tokens, engine);
    for (const line of result.lines) process.stdout.write(line + "\n");
    if (result.stop) break;
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, main };
