"use strict";

const fs = require("fs");
const { LexError, ensureKeys, lexLine, parseIntStrict } = require("./lexer");
const { initGame, placeBlock, undoMoves } = require("./ops");
const { renderState, stats } = require("./metrics");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { queryRuns } = require("./search");

function showState(registry, args) {
  ensureKeys(args, ["run"]);
  const id = parseIntStrict(args, "run", false, null, 1, null);
  if (id === null) {
    const run = registry.active();
    if (run === null) throw new LexError("NO_ACTIVE");
    return renderState(run);
  }
  const run = registry.get(id);
  if (run === null) throw new LexError("RUN_NOT_FOUND");
  return renderState(run);
}

function dispatch(command, args, registry, journal) {
  if (command === "INIT") return { lines: initGame(registry, journal, args), stop: false };
  if (command === "PLACE") return { lines: placeBlock(registry, journal, args), stop: false };
  if (command === "UNDO") return { lines: undoMoves(registry, journal, args), stop: false };
  if (command === "STATE") return { lines: showState(registry, args), stop: false };
  if (command === "QUERY") return { lines: queryRuns(registry, args), stop: false };
  if (command === "STATS") return { lines: stats(registry, args), stop: false };
  if (command === "EXIT" || command === "QUIT") {
    ensureKeys(args, []);
    return { lines: [], stop: true };
  }
  throw new LexError("UNKNOWN_COMMAND");
}

function main() {
  const registry = createRegistry();
  const journal = createJournal();
  const input = fs.readFileSync(0, "utf8");
  const rawLines = input.split(/\r?\n/);
  for (const raw of rawLines) {
    try {
      const parsed = lexLine(raw);
      if (parsed === null) continue;
      const result = dispatch(parsed.command, parsed.args, registry, journal);
      for (const line of result.lines) console.log(line);
      if (result.stop) break;
    } catch (error) {
      if (error instanceof LexError) console.log(`ERR ${error.code}`);
      else console.log("ERR BAD_SYNTAX");
    }
  }
  return 0;
}

if (require.main === module) main();
module.exports = { main, dispatch, showState };
