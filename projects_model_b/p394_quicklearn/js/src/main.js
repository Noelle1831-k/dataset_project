"use strict";

const fs = require("fs");
const { ProtocolError, tokenizeLine } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { createSearch } = require("./search");
const { evaluateMetrics } = require("./metrics");

function dispatch(command, fields, context) {
  if (command === "REGISTER") return context.operations.register(fields);
  if (command === "UPDATE") return context.operations.update(fields);
  if (command === "REMOVE") return context.operations.remove(fields);
  if (command === "ROLLBACK") return context.operations.rollback(fields);
  if (command === "FILTER") return context.search.filter(fields);
  if (command === "LEADERBOARD") return context.search.leaderboard(fields);
  if (command === "REPORT") return context.metrics.report(fields);
  if (command === "EXIT" || command === "QUIT") return { lines: [], stop: true };
  return { lines: ["ERR SYNTAX"], stop: false };
}

function run(text) {
  const repository = createRegistry();
  const journal = createJournal();
  const context = {
    operations: createOperations(repository, journal),
    search: createSearch(repository),
    metrics: evaluateMetrics(repository),
  };
  const output = [];
  let stop = false;
  for (const raw of text.split(/\r?\n/)) {
    if (stop) break;
    const line = raw.trim();
    if (line === "") continue;
    try {
      const request = tokenizeLine(line);
      const result = dispatch(request.command, request.fields, context);
      output.push(...result.lines);
      stop = result.stop;
    } catch (error) {
      output.push(`ERR ${error instanceof ProtocolError ? error.code : "ARG"}`);
    }
  }
  return output.length === 0 ? "" : output.join("\n") + "\n";
}

if (require.main === module) {
  process.stdout.write(run(fs.readFileSync(0, "utf8")));
}

module.exports = { run, dispatch };
