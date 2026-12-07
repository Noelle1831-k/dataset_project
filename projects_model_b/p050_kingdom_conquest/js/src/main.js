"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { renderFilter } = require("./search");
const { renderReport } = require("./metrics");

function rejectArgs(args) {
  if (Object.keys(args).length > 0) throw new lexer.LexError("ARG");
}

function dispatch(command, args, repository, engine) {
  if (command === "EXIT" || command === "QUIT") {
    rejectArgs(args);
    return { lines: [], stop: true };
  }
  if (command === "INIT") return { lines: engine.applyInit(args), stop: false };
  if (!repository.initialized()) throw new lexer.LexError("STATE");
  switch (command) {
    case "DEVELOP":
      return { lines: engine.applyDevelop(args), stop: false };
    case "MARCH":
      return { lines: engine.applyMarch(args), stop: false };
    case "STEP":
      return { lines: engine.applyStep(args), stop: false };
    case "UNDO":
      return { lines: engine.applyUndo(args), stop: false };
    case "FILTER":
      return { lines: renderFilter(repository.state, args), stop: false };
    case "REPORT":
      rejectArgs(args);
      return { lines: renderReport(repository.state), stop: false };
    default:
      throw new lexer.LexError("UNKNOWN");
  }
}

function run(text) {
  const repository = createRegistry();
  const journal = createJournal();
  const engine = createEngine(repository, journal);
  const output = [];
  for (const line of text.split("\n")) {
    try {
      const decoded = lexer.parseLine(line);
      if (decoded === null) continue;
      const outcome = dispatch(decoded.command, decoded.args, repository, engine);
      output.push(...outcome.lines);
      if (outcome.stop) break;
    } catch (err) {
      if (err instanceof lexer.LexError) output.push("ERR " + err.code);
      else throw err;
    }
  }
  return output;
}

function main() {
  const transcript = fs.readFileSync(0, "utf8");
  process.stdout.write(run(transcript).join("\n") + "\n");
  return 0;
}

if (require.main === module) process.exitCode = main();

module.exports = { dispatch, run };
