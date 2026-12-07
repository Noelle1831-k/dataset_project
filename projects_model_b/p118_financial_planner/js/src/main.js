"use strict";

const fs = require("fs");

const domain = require("./domain");
const journal = require("./journal");
const lexer = require("./lexer");
const metrics = require("./metrics");
const ops = require("./ops");
const registry = require("./registry");
const search = require("./search");

const STOP_WORDS = ["EXIT", "QUIT"];
const BOARD_METRICS = ["spend", "util", "funded"];

/** Route one command to operations, report or leaderboard. */
function dispatch(engine, command, tokens) {
  if (command === "REPORT") {
    const pairs = lexer.requireKeys(
      lexer.parsePairs(tokens, ["period"]),
      ["period"]
    );
    const spec = search.parsePeriod(pairs.period);
    const selected = search.selectEntries(engine.registry.entries, spec);
    return [metrics.formatReport(metrics.summarize(selected, pairs.period))];
  }
  if (command === "LEADERBOARD") {
    const pairs = lexer.requireKeys(
      lexer.parsePairs(tokens, ["metric", "k"]),
      ["metric"]
    );
    const metric = lexer.decodeChoice(pairs.metric, BOARD_METRICS);
    const wanted = "k" in pairs ? lexer.decodeInt(pairs.k, 1, 100) : 3;
    let rows;
    let unit;
    if (metric === "spend") {
      rows = search.spendRows(engine.registry.entries);
      unit = "cents";
    } else if (metric === "util") {
      rows = search.utilRows(engine.registry);
      unit = "bp";
    } else {
      rows = search.fundedRows(engine.registry);
      unit = "cents";
    }
    return metrics.formatLeaderboard(metric, search.topK(rows, wanted), unit);
  }
  return engine.apply(command, tokens);
}

/** Process one raw line; null signals a requested stop. */
function handle(engine, raw) {
  let tokens;
  try {
    tokens = lexer.tokenize(raw);
  } catch (error) {
    return [`ERR ${error.code}`];
  }
  if (tokens === null) {
    return [];
  }
  const command = lexer.commandOf(tokens);
  if (STOP_WORDS.includes(command)) {
    return null;
  }
  try {
    return dispatch(engine, command, tokens);
  } catch (error) {
    if (error instanceof domain.DomainError || error instanceof lexer.LexError) {
      return [`ERR ${error.code}`];
    }
    return ["ERR BAD_SYNTAX"];
  }
}

/** Read the whole protocol stream and emit every response line. */
function run(text) {
  const reg = registry.createRegistry();
  const log = journal.createJournal(reg);
  const engine = ops.createEngine(reg, log);
  const lines = text.split(/\r?\n/);
  for (const raw of lines) {
    const result = handle(engine, raw);
    if (result === null) {
      break;
    }
    for (const line of result) {
      console.log(line);
    }
  }
}

/** Entry point. */
function main() {
  run(fs.readFileSync(0, "utf8"));
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, handle, run, main };
