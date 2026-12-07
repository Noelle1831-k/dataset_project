"use strict";

const fs = require("fs");
const { ProtocolError, tokenize } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { runSearch } = require("./search");
const { renderReport } = require("./metrics");

function dispatch(engine, registry, command, args) {
  switch (command) {
    case "REGISTER": return [engine.register(args)];
    case "UPDATE": return [engine.update(args)];
    case "REMOVE": return [engine.remove(args)];
    case "MENTOR": return [engine.mentor(args)];
    case "ROLLBACK": return [engine.rollback(args)];
    case "SEARCH": return runSearch(registry, args);
    case "REPORT":
      if (Object.keys(args).length !== 0) throw new ProtocolError("SYNTAX");
      return renderReport(registry);
    default: return ["ERR UNKNOWN"];
  }
}

function execute(input) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperations(registry, journal);
  const output = [];
  let stopped = false;
  for (const raw of input.split("\n")) {
    if (stopped) break;
    try {
      const parsed = tokenize(raw);
      if (parsed === null) continue;
      if (parsed.command === "EXIT" || parsed.command === "QUIT") {
        if (Object.keys(parsed.args).length !== 0) {
          output.push("ERR SYNTAX");
          continue;
        }
        stopped = true;
        continue;
      }
      const lines = dispatch(engine, registry, parsed.command, parsed.args);
      for (const line of lines) output.push(line);
    } catch (error) {
      output.push("ERR " + (error instanceof ProtocolError ? error.code : "BAD_ARG"));
    }
  }
  return { lines: output, stopped };
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const result = execute(input);
  if (result.lines.length > 0) process.stdout.write(result.lines.join("\n") + "\n");
}

if (require.main === module) main();

module.exports = { execute, main };
