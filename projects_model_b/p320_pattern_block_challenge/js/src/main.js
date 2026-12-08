"use strict";
// Command router and deterministic stdin-to-stdout loop.

const fs = require("fs");
const { LexError, tokenize, noArgs } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal, undo } = require("./journal");
const { actionInit, actionPlace, actionMove, actionRemove } = require("./ops");
const { query } = require("./search");
const { renderReport } = require("./metrics");

function createState() {
  return {
    initialized: false,
    level: 0,
    rows: 0,
    cols: 0,
    registry: createRegistry(),
    journal: createJournal(),
  };
}

function dispatch(game, command, args) {
  if (command === "INIT") return [actionInit(game, args)];
  if (command === "PLACE") return [actionPlace(game, args)];
  if (command === "MOVE") return [actionMove(game, args)];
  if (command === "REMOVE") return [actionRemove(game, args)];
  if (command === "UNDO") {
    if (!game.initialized) throw new LexError("NO_INIT");
    return [undo(game, args)];
  }
  if (command === "REPORT") {
    if (!game.initialized) throw new LexError("NO_INIT");
    const result = query(game, args);
    return renderReport(game, result.rows, result.hint, result.empty);
  }
  throw new LexError("CMD");
}

function run(lines) {
  const game = createState();
  const output = [];
  for (const line of lines) {
    if (line.trim().length === 0) continue;
    try {
      const parsed = tokenize(line);
      if (parsed === null) continue;
      if (parsed.command === "EXIT" || parsed.command === "QUIT") {
        noArgs(parsed.args);
        break;
      }
      for (const rendered of dispatch(game, parsed.command, parsed.args)) {
        output.push(rendered);
      }
    } catch (error) {
      if (error instanceof LexError) output.push("ERR " + error.code);
      else output.push("ERR ARG");
    }
  }
  return output;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const result = run(text.split(/\r?\n/));
  if (result.length > 0) process.stdout.write(result.join("\n") + "\n");
}

if (require.main === module) main();
module.exports = { createState, dispatch, run, main };
