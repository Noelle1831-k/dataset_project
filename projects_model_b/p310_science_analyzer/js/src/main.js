"use strict";

const fs = require("fs");
const { LexError, tokenize } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { selectGroup, filterRequest, leaderboardRequest } = require("./search");
const { renderReport, renderFilter, renderLeaderboard } = require("./metrics");

function dispatch(command, pairs, registry, engine) {
  if (command === "EXIT" || command === "QUIT") {
    return { lines: "", stop: true };
  }
  if (command === "REGISTER") return { lines: engine.register(pairs), stop: false };
  if (command === "UPDATE") return { lines: engine.update(pairs), stop: false };
  if (command === "REMOVE") return { lines: engine.remove(pairs), stop: false };
  if (command === "ROLLBACK") return { lines: engine.rollback(pairs), stop: false };
  if (command === "FILTER") return { lines: renderFilter(filterRequest(registry, pairs)), stop: false };
  if (command === "REPORT") {
    const selection = selectGroup(registry, pairs);
    if (selection.items.length === 0) throw new LexError("EMPTY");
    return { lines: renderReport(selection.items, selection.group), stop: false };
  }
  if (command === "LEADERBOARD") {
    const ranked = leaderboardRequest(registry, pairs);
    if (ranked.items.length === 0) throw new LexError("EMPTY");
    return { lines: renderLeaderboard(ranked.items), stop: false };
  }
  throw new LexError("SYNTAX");
}

function main() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  for (const raw of lines) {
    try {
      const parsed = tokenize(raw);
      if (parsed === null) continue;
      const result = dispatch(parsed.command, parsed.pairs, registry, engine);
      if (result.lines) console.log(result.lines);
      if (result.stop) break;
    } catch (error) {
      console.log("ERR " + (error instanceof LexError ? error.code : "ARG"));
    }
  }
  return 0;
}

if (require.main === module) main();
module.exports = { dispatch, main };
