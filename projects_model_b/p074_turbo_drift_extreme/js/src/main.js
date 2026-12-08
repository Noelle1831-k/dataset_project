"use strict";

const fs = require("fs");
const { parseFields, tokenize, requireKeys, LexError } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine, failure } = require("./ops");
const { executeFilter, executeLeaderboard } = require("./search");
const { evaluateMetrics, renderStats } = require("./metrics");

function handleCommand(engine, repository, command, fields) {
  if (command === "EXIT" || command === "QUIT") {
    return { ok: true, lines: [], stop: true };
  }
  if (command === "REGISTER") return engine.register(fields);
  if (command === "TUNE") return engine.tune(fields);
  if (command === "RUN") return engine.run(fields);
  if (command === "UNDO") {
    if (Object.keys(fields).length > 0) return failure("ARG");
    return engine.undo();
  }
  if (command === "FILTER") return executeFilter(repository, fields);
  if (command === "LEADERBOARD") return executeLeaderboard(repository, fields);
  if (command === "STATS") {
    requireKeys(fields, [], []);
    return { ok: true, lines: [renderStats(evaluateMetrics(repository.allDrivers()))], stop: false };
  }
  return failure("CMD");
}

function processLine(engine, repository, line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) return { ok: true, lines: [], stop: false };
  const command = tokens[0].toUpperCase();
  const fields = parseFields(tokens.slice(1));
  return handleCommand(engine, repository, command, fields);
}

function runCli(text) {
  const repository = createRegistry();
  const engine = createOperationEngine(repository, createJournal());
  for (const line of text.split(/\r?\n/)) {
    let result;
    try {
      result = processLine(engine, repository, line);
    } catch (error) {
      if (!(error instanceof LexError) && !(error instanceof TypeError)) throw error;
      result = { ok: false, lines: ["ERR ARG"], stop: false };
    }
    for (const output of result.lines) process.stdout.write(output + "\n");
    if (result.stop) break;
  }
  return 0;
}

if (require.main === module) {
  runCli(fs.readFileSync(0, "utf8"));
}

module.exports = { handleCommand, processLine, runCli };
