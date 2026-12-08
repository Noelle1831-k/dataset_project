"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const registry = require("./registry");
const journal = require("./journal");
const ops = require("./ops");
const search = require("./search");
const metrics = require("./metrics");

function createCommandEngine() {
  const repository = registry.createRegistry();
  const journalLog = journal.createJournal();
  const operations = ops.createOperations(repository, journalLog);

  function report(args) {
    try {
      if (args.length === 0) {
        if (repository.count() === 0) return ["ERR EMPTY"];
        return metrics.aggregateLines(repository);
      }
      const pairs = lexer.parseAssignments(args);
      if (pairs.length !== 1 || pairs[0].key !== "id") return ["ERR ARG"];
      const track = repository.get(pairs[0].value);
      if (track === undefined) return ["ERR NOT_FOUND"];
      return [metrics.formatTrack(metrics.view(track))];
    } catch (error) {
      return ["ERR " + error.message];
    }
  }

  function handle(tokens) {
    const command = lexer.commandName(tokens[0]);
    const args = tokens.slice(1);
    if (command === "EXIT" || command === "QUIT") {
      return { lines: args.length ? ["ERR ARG"] : [], stop: true };
    }
    switch (command) {
      case "REGISTER":
        return { lines: [operations.register(args)], stop: false };
      case "UPDATE":
        return { lines: [operations.update(args)], stop: false };
      case "REMOVE":
        return { lines: [operations.remove(args)], stop: false };
      case "ROLLBACK":
        return { lines: [operations.rollback(args)], stop: false };
      case "FILTER": {
        try {
          const query = search.parseQuery(args);
          const rows = search.select(repository, query);
          const lines = ["FILTER count=" + rows.length];
          for (const row of rows) lines.push(metrics.formatRow(row));
          return { lines, stop: false };
        } catch (error) {
          return { lines: ["ERR " + error.message], stop: false };
        }
      }
      case "REPORT":
        return { lines: report(args), stop: false };
      default:
        return { lines: ["ERR UNKNOWN"], stop: false };
    }
  }

  return { handle };
}

function run() {
  const input = fs.readFileSync(0, "utf8");
  const engine = createCommandEngine();
  const output = [];
  for (const raw of input.split("\n")) {
    let tokens;
    try {
      tokens = lexer.splitLine(raw);
    } catch (error) {
      output.push("ERR " + error.message);
      continue;
    }
    if (tokens.length === 0) continue;
    let result;
    try {
      result = engine.handle(tokens);
    } catch (error) {
      result = { lines: ["ERR INTERNAL"], stop: false };
    }
    for (const line of result.lines) output.push(line);
    if (result.stop) break;
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
}

run();
