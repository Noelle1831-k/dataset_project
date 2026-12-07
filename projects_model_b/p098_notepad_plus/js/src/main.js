"use strict";
const fs = require("fs");
const lexer = require("./lexer");
const domain = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { searchDocuments, leaderboard } = require("./search");
const { report } = require("./metrics");

function dispatch(verb, fields, engine, registry, journal) {
  if (verb === "CREATE") return engine.create(fields);
  if (verb === "EDIT") return engine.edit(fields);
  if (verb === "UNDO") return engine.undo(fields);
  if (verb === "REMOVE") return engine.remove(fields);
  if (verb === "SEARCH") return searchDocuments(registry.ordered(), fields);
  if (verb === "REPORT") return report(registry, journal, fields);
  if (verb === "LEADERBOARD") return leaderboard(registry.ordered(), fields);
  return { ok: false, lines: [], code: "SYNTAX" };
}

function run(input) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const lines = input.split(/\r?\n/);
  for (const line of lines) {
    if (line.trim().length === 0) continue;
    const parsed = lexer.parseLine(line);
    if (!parsed.ok) {
      console.log(`ERR ${parsed.code}`);
      continue;
    }
    if (parsed.verb === "EXIT" || parsed.verb === "QUIT") break;
    const result = dispatch(parsed.verb, parsed.fields, engine, registry, journal);
    if (result.ok) {
      for (const output of result.lines) console.log(output);
    } else {
      console.log(`ERR ${result.code}`);
    }
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  return run(input);
}

if (require.main === module) {
  const code = main();
  process.exitCode = code;
}

module.exports = { dispatch, run, main, domain };
