"use strict";
const fs = require("fs");
const { CliError, tokenize, decodeFields } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { filterRoutes, rankRoutes } = require("./search");
const { computeReport, formatReport } = require("./metrics");
function executeCommand(command, tokens, registry, journal, engine) {
  if (command === "REGISTER") return engine.register(tokens);
  if (command === "UPDATE") return engine.update(tokens);
  if (command === "REMOVE") return engine.remove(tokens);
  if (command === "ROLLBACK") return engine.rollback(tokens);
  if (command === "FILTER") return filterRoutes(registry, tokens);
  if (command === "RANK") return rankRoutes(registry, tokens);
  if (command === "REPORT") {
    decodeFields(tokens, [], []);
    return formatReport(computeReport(registry, journal));
  }
  throw new CliError("ERR_SYNTAX");
}
function run() {
  const registry = createRegistry();
  const journal = createJournal(registry);
  const engine = createOperationEngine(registry, journal);
  const lines = fs.readFileSync(0, "utf8").split(/\r?\n/);
  const output = [];
  for (const line of lines) {
    const tokens = tokenize(line);
    if (tokens.length === 0) continue;
    const command = tokens[0].toUpperCase();
    if (command === "EXIT" || command === "QUIT") break;
    try {
      output.push(executeCommand(command, tokens.slice(1), registry, journal, engine));
    } catch (error) {
      if (error instanceof CliError && error.code.startsWith("ERR_")) {
        output.push("ERR " + error.code.slice(4));
      } else {
        output.push("ERR SYNTAX");
      }
    }
  }
  process.stdout.write(output.length ? output.join("\n") + "\n" : "");
}
run();
