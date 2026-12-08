// Table router and synchronous stdin-to-stdout loop for the snippet engine.
"use strict";

const fs = require("fs");
const { CommandError, parseLine } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");

function dispatch(engine, line) {
  const parsed = parseLine(line);
  if (parsed.command === "EXIT" || parsed.command === "QUIT") {
    return { lines: [], stop: true };
  }
  let lines;
  switch (parsed.command) {
    case "REGISTER":
      lines = engine.register(parsed.args);
      break;
    case "UPDATE":
      lines = engine.update(parsed.args);
      break;
    case "REMOVE":
      lines = engine.remove(parsed.args);
      break;
    case "ROLLBACK":
      lines = engine.rollback(parsed.args);
      break;
    case "SEARCH":
      lines = engine.search(parsed.args);
      break;
    case "REPORT":
      lines = engine.report(parsed.args);
      break;
    case "INSPECT":
      lines = engine.inspect(parsed.args);
      break;
    default:
      throw new CommandError("SYNTAX");
  }
  return { lines, stop: false };
}

function run(input) {
  const engine = createOperationEngine(createRegistry(), createJournal());
  const output = [];
  for (const raw of input.split(/\r?\n/)) {
    const line = raw.trim();
    if (!line) continue;
    try {
      const result = dispatch(engine, line);
      output.push(...result.lines);
      if (result.stop) break;
    } catch (error) {
      if (!(error instanceof CommandError)) throw error;
      output.push(`ERR ${error.code}`);
    }
  }
  return output.length ? output.join("\n") + "\n" : "";
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  process.stdout.write(run(input));
  return 0;
}

if (require.main === module) {
  main();
}

module.exports = { dispatch, run, main };
