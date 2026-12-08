"use strict";
// stdin/stdout command router for TaskOrganizer.
const fs = require("fs");
const { LexError, tokenize, ensureKeys } = require("./lexer");
const { createRegistry } = require("./registry");
const { createEngine } = require("./ops");
const { filterTasks, leaderboard } = require("./search");
const { evaluateReport } = require("./metrics");

function dispatch(engine, command, args) {
  if (command === "REGISTER") return { lines: [engine.register(args)], stop: false };
  if (command === "UPDATE") return { lines: [engine.update(args)], stop: false };
  if (command === "REMOVE") return { lines: [engine.remove(args)], stop: false };
  if (command === "ROLLBACK") return { lines: [engine.rollback(args)], stop: false };
  if (command === "FILTER") return { lines: filterTasks(engine.registry, args), stop: false };
  if (command === "LEADERBOARD") return { lines: leaderboard(engine.registry, args), stop: false };
  if (command === "REPORT") {
    ensureKeys(args, []);
    return { lines: [evaluateReport(engine.registry)], stop: false };
  }
  if (command === "EXIT" || command === "QUIT") {
    if (Object.keys(args).length > 0) throw new LexError("SYNTAX");
    return { lines: [], stop: true };
  }
  throw new LexError("SYNTAX");
}

function main() {
  const engine = createEngine(createRegistry());
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split("\n")) {
    const line = raw.trim();
    if (!line) continue;
    let result;
    try {
      const parsed = tokenize(line);
      result = dispatch(engine, parsed.cmd, parsed.args);
    } catch (error) {
      result = { lines: [`ERR ${error.code || "SYNTAX"}`], stop: false };
    }
    if (result.lines.length > 0) process.stdout.write(result.lines.join("\n") + "\n");
    if (result.stop) break;
  }
  return 0;
}

if (require.main === module) process.exitCode = main();
module.exports = { dispatch, main };
