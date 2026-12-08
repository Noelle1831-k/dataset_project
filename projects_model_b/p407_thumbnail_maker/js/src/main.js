"use strict";

const fs = require("fs");
const { createRegistry } = require("./registry");
const { createOperationEngine } = require("./ops");
const { createJournal } = require("./journal");
const { filterProjects, leaderboard } = require("./search");
const { evaluateMetrics } = require("./metrics");
const { splitLine, parseIntStrict, validIdentifier } = require("./lexer");

const MUTATING = new Set(["CREATE", "UPDATE", "REMOVE", "RENDER"]);

function run(input) {
  const registry = createRegistry();
  const engine = createOperationEngine(registry);
  const journal = createJournal(registry.snapshot());
  const metrics = evaluateMetrics(registry);
  const output = [];

  function emit(result) {
    if (result.ok) {
      for (const line of result.lines) {
        output.push(line);
      }
    } else {
      output.push(`ERR ${result.code}`);
    }
  }

  function route(tokens) {
    const command = tokens[0].toUpperCase();
    const args = tokens.slice(1);
    if (MUTATING.has(command)) {
      let result;
      if (command === "CREATE") {
        result = engine.create(args);
      } else if (command === "UPDATE") {
        result = engine.update(args);
      } else if (command === "REMOVE") {
        result = engine.remove(args);
      } else {
        result = engine.render(args);
      }
      if (result.ok) {
        journal.record(command, registry.snapshot());
      }
      emit(result);
      return;
    }
    if (command === "FILTER") {
      emit(filterProjects(registry, args));
    } else if (command === "LEADERBOARD") {
      emit(leaderboard(registry, args));
    } else if (command === "REPORT") {
      if (args.length === 0) {
        const line = metrics.summaryLine();
        output.push(line === null ? "ERR EMPTY" : line);
      } else if (args.length === 1 && validIdentifier(args[0])) {
        const line = metrics.projectLine(args[0]);
        output.push(line === null ? "ERR NOT_FOUND" : line);
      } else {
        output.push("ERR ARG");
      }
    } else if (command === "ROLLBACK") {
      if (args.length !== 1) {
        output.push("ERR SYNTAX");
        return;
      }
      const steps = parseIntStrict(args[0]);
      if (steps === null) {
        output.push("ERR ARG");
        return;
      }
      const result = journal.rollback(registry, steps);
      output.push(result.ok
        ? `OK ROLLBACK steps=${steps} remaining=${result.remaining}`
        : `ERR ${result.code}`);
    } else {
      output.push("ERR SYNTAX");
    }
  }

  const lines = input.split(/\r?\n/);
  for (let index = 0; index < lines.length; index += 1) {
    const parsed = splitLine(lines[index]);
    if (!parsed.ok) {
      output.push("ERR SYNTAX");
      continue;
    }
    if (parsed.tokens.length === 0) {
      continue;
    }
    const command = parsed.tokens[0].toUpperCase();
    if (command === "EXIT" || command === "QUIT") {
      break;
    }
    try {
      route(parsed.tokens);
    } catch (error) {
      output.push("ERR STATE");
    }
  }
  return output;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const lines = run(input);
  if (lines.length > 0) {
    process.stdout.write(`${lines.join("\n")}\n`);
  }
}

if (require.main === module) {
  main();
}

module.exports = { run };
