"use strict";

// Table-style command router and synchronous stdin-to-stdout loop.
const fs = require("fs");
const { LexError, parseLine } = require("./lexer");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { createRegistry } = require("./registry");
const { runQuery } = require("./search");

function dispatch(engine, registry, command, fields) {
  switch (command) {
    case "INIT": return [engine.initialize(fields)];
    case "BUILD": return [engine.build(fields)];
    case "UPGRADE": return [engine.upgrade(fields)];
    case "DEMOLISH": return [engine.demolish(fields)];
    case "STEP": return [engine.step(fields)];
    case "ROLLBACK": return [engine.rollback(fields)];
    case "QUERY": return runQuery(registry, fields);
    default: throw new LexError("COMMAND");
  }
}

function runStream(source) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperations(registry, journal);
  const lines = source.split(/\r?\n/);
  for (const raw of lines) {
    const line = raw.trim();
    if (line === "") continue;
    try {
      const parsed = parseLine(line);
      if (parsed === null) continue;
      if (parsed.command === "EXIT" || parsed.command === "QUIT") break;
      for (const output of dispatch(engine, registry, parsed.command, parsed.fields)) {
        console.log(output);
      }
    } catch (error) {
      const code = error instanceof LexError ? error.code : "SYNTAX";
      console.log(`ERR ${code}`);
    }
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  return runStream(input);
}

if (require.main === module) {
  process.exit(main());
}

module.exports = { dispatch, runStream, main };
