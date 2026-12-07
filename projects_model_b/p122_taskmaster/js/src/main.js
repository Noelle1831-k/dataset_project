"use strict";

const fs = require("fs");
const { LexError, tokenize } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { filterTasks, schedule } = require("./search");
const { report } = require("./metrics");

function createCli() {
  const repo = createRegistry();
  const journal = createJournal(repo.encodeState());
  const engine = createOperationEngine(repo, journal);

  function dispatch(verb, args) {
    if (verb === "ADD") return engine.add(args);
    if (verb === "UPDATE") return engine.update(args);
    if (verb === "REMOVE") return engine.remove(args);
    if (verb === "ROLLBACK") return engine.rollback(args);
    if (verb === "FILTER") return filterTasks(repo, args);
    if (verb === "SCHEDULE") return schedule(repo, args);
    if (verb === "REPORT") return report(repo);
    throw new LexError("SYNTAX");
  }

  return { dispatch };
}

function main() {
  const cli = createCli();
  const text = fs.readFileSync(0, "utf8");
  const lines = text.split(/\r?\n/);
  for (let index = 0; index < lines.length; index += 1) {
    const raw = lines[index];
    if (raw.trim() === "") continue;
    try {
      const parsed = tokenize(raw);
      if (parsed.verb === "EXIT" || parsed.verb === "QUIT") return 0;
      process.stdout.write(`${cli.dispatch(parsed.verb, parsed.args)}\n`);
    } catch (error) {
      if (error instanceof LexError) {
        process.stdout.write(`ERR ${error.code}\n`);
      } else {
        process.stdout.write("ERR SYNTAX\n");
      }
    }
  }
  return 0;
}

if (require.main === module) process.exitCode = main();
module.exports = { createCli, main };
