// stdin command loop and table-driven dispatch for the converter.
const fs = require("fs");
const journalModule = require("./journal");
const lexer = require("./lexer");
const metrics = require("./metrics");
const opsModule = require("./ops");
const registryModule = require("./registry");
const search = require("./search");

function handleRollback(tokens, engine, journal) {
  const steps = lexer.parseIntToken(tokens[1], 1, 1024);
  if (steps === null) return { lines: ["ERR ARG"], stop: false };
  if (journal.empty()) return { lines: ["ERR EMPTY"], stop: false };
  const restored = journal.rollback(engine.registry, steps);
  const line = `OK ROLLBACK steps=${steps} restored=${restored} `
    + `datasets=${engine.registry.count()}`;
  return { lines: [line], stop: false };
}

function dispatch(line, engine, journal) {
  const tokens = lexer.tokenize(line);
  if (tokens.length === 0) return { lines: [], stop: false };
  const command = tokens[0].toUpperCase();
  if (command === "EXIT" || command === "QUIT") return { lines: [], stop: true };
  let result = "ERR SYNTAX";
  let rows = [];
  if (command === "DEFINE" && tokens.length === 4) {
    const answer = engine.define(tokens[1], tokens[2], tokens[3]);
    result = answer.result;
    rows = answer.rows;
  } else if (command === "APPEND" && tokens.length === 3) {
    const answer = engine.append(tokens[1], tokens[2]);
    result = answer.result;
    rows = answer.rows;
  } else if (command === "CONVERT" && tokens.length === 5) {
    const answer = engine.convert(tokens[1], tokens[2], tokens[3], tokens[4]);
    result = answer.result;
    rows = answer.rows;
  } else if (command === "FILTER" && tokens.length === 5) {
    const answer = search.filterRows(engine.registry, tokens[1], tokens[2], tokens[3], tokens[4]);
    result = answer.result;
    rows = answer.rows;
  } else if (command === "RANK" && tokens.length === 4) {
    const answer = search.rankRows(engine.registry, tokens[1], tokens[2], tokens[3]);
    result = answer.result;
    rows = answer.rows;
  } else if (command === "REPORT" && tokens.length === 3) {
    result = metrics.reportColumn(engine.registry, tokens[1], tokens[2]);
  } else if (command === "ROLLBACK" && tokens.length === 2) {
    return handleRollback(tokens, engine, journal);
  }
  if ((command === "FILTER" || command === "RANK") && rows.length > 0) {
    return { lines: rows.concat([result]), stop: false };
  }
  return { lines: [result], stop: false };
}

function main() {
  const registry = registryModule.createRegistry();
  const journal = journalModule.createJournal();
  const engine = opsModule.createOperationEngine(registry, journal);
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (let i = 0; i < lines.length; i += 1) {
    const answer = dispatch(lines[i], engine, journal);
    for (let j = 0; j < answer.lines.length; j += 1) console.log(answer.lines[j]);
    if (answer.stop) break;
  }
  process.exitCode = 0;
}

main();
