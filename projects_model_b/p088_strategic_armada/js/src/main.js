"use strict";
const fs = require("fs");
const { CommandError, tokenize, splitCommand } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { applyFilter } = require("./search");
const { evaluateMetrics } = require("./metrics");

function dispatch(command, args, registry, operations) {
  switch (command) {
    case "REGISTER": return operations.register(args);
    case "UPGRADE": return operations.upgrade(args);
    case "DEPLOY": return operations.deploy(args);
    case "ENGAGE": return operations.engage(args);
    case "ROLLBACK": return operations.rollback(args);
    case "FILTER": return applyFilter(registry, args);
    case "REPORT": if (args.length > 0) throw new CommandError("SYNTAX"); return evaluateMetrics(registry, operations);
    default: throw new CommandError("SYNTAX");
  }
}

function run(text) {
  const registry = createRegistry();
  const operations = createOperations(registry, createJournal());
  const output = [];
  for (const raw of text.split(/\r?\n/)) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) continue;
    const { command, args } = splitCommand(tokens);
    if (command === "EXIT" || command === "QUIT") { output.push("BYE"); break; }
    try {
      const result = dispatch(command, args, registry, operations);
      for (const line of result.lines) output.push(line);
    } catch (error) {
      output.push(`ERR ${error instanceof CommandError ? error.code : "SYNTAX"}`);
    }
  }
  process.stdout.write(output.length ? output.join("\n") + "\n" : "");
}

run(fs.readFileSync(0, "utf8"));
