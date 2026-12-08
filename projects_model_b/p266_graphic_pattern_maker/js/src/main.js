"use strict";

const fs = require("fs");
const { CliError, tokenize, parseFields } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { selectPatterns, leaderboard } = require("./search");
const { reportLines, renderItem } = require("./metrics");

function dispatch(command, fields, registry, operations) {
  const handlers = {
    DEFINE: operations.define, UPDATE: operations.update,
    REMOVE: operations.remove, ROLLBACK: operations.rollback,
  };
  if (handlers[command]) return handlers[command](fields);
  if (command === "FILTER") {
    const { matches, limit } = selectPatterns(registry, fields);
    return [`FILTER count=${matches.length}`].concat(matches.slice(0, limit).map(renderItem));
  }
  if (command === "LEADERBOARD") {
    const ranked = leaderboard(registry, fields);
    return [`LEADERBOARD count=${ranked.length}`].concat(
      ranked.map((pattern, index) => `RANK pos=${index + 1} id=${pattern.pid} score=${pattern.score}`));
  }
  if (command === "REPORT") {
    if (Object.keys(fields).length > 0) throw new CliError("ERR_ARG");
    return reportLines(registry.all());
  }
  throw new CliError("ERR_SYNTAX");
}

function run() {
  const registry = createRegistry();
  const operations = createOperations(registry, createJournal());
  const source = fs.readFileSync(0, "utf8");
  const output = [];
  for (const line of source.split(/\r?\n/)) {
    if (line.trim() === "") continue;
    try {
      const { command, tokens } = tokenize(line);
      if (command === "EXIT" || command === "QUIT") {
        if (tokens.length > 0) throw new CliError("ERR_SYNTAX");
        break;
      }
      const fields = parseFields(tokens);
      output.push(...dispatch(command, fields, registry, operations));
    } catch (error) {
      if (!(error instanceof CliError)) throw error;
      output.push(`ERR ${error.code.slice(4)}`);
    }
  }
  if (output.length > 0) process.stdout.write(`${output.join("\n")}\n`);
}

run();
