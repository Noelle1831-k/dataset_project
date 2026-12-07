"use strict";
// stdin/stdout command dispatcher.
const fs = require("fs");
const { parseLine } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { applyFilter, leaderboard } = require("./search");

function handle(engine, registry, command, pairs) {
  if (command === "REGISTER") return engine.register(pairs);
  if (command === "UPDATE") return engine.update(pairs);
  if (command === "REMOVE") return engine.remove(pairs);
  if (command === "ROLLBACK") return engine.rollback(pairs);
  if (command === "INSPECT") return engine.inspect(pairs);
  if (command === "FILTER") return applyFilter(registry, pairs);
  if (command === "LEADERBOARD") return leaderboard(registry, pairs);
  return ["ERR COMMAND"];
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  for (const raw of input.split("\n")) {
    const line = raw.trim();
    if (!line) continue;
    const parsed = parseLine(line);
    if (parsed.error === "EMPTY") continue;
    if (parsed.command === "EXIT" || parsed.command === "QUIT") break;
    if (parsed.error !== null || parsed.pairs === null) {
      console.log(`ERR ${parsed.error || "SYNTAX"}`);
      continue;
    }
    for (const output of handle(engine, registry, parsed.command, parsed.pairs)) {
      console.log(output);
    }
  }
}

main();
