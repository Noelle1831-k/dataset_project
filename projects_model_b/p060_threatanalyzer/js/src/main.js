"use strict";
const fs = require("fs");
const { fail, splitFields, tokenize } = require("./lexer");
const { createEngine } = require("./ops");
const { filterRows, leaderboard, rankValue } = require("./search");
const { renderRank, renderReport, renderThreat } = require("./metrics");

function dispatch(engine, tokens) {
  const command = tokens[0];
  if (command === "EXIT" || command === "QUIT") {
    if (tokens.length !== 1) fail("arg");
    return true;
  }
  let lines;
  if (command === "REGISTER") lines = engine.register(splitFields(tokens.slice(1)));
  else if (command === "UPDATE") lines = engine.update(splitFields(tokens.slice(1)));
  else if (command === "REMOVE") lines = engine.remove(splitFields(tokens.slice(1)));
  else if (command === "ROLLBACK") lines = engine.rollback(splitFields(tokens.slice(1)));
  else if (command === "FILTER") {
    const rows = filterRows(engine.registry, tokens.slice(1));
    lines = rows.map(renderThreat).concat([`COUNT ${rows.length}`]);
  } else if (command === "LEADERBOARD") {
    const board = leaderboard(engine.registry, splitFields(tokens.slice(1)));
    lines = board.rows.map((threat, index) => renderRank(index + 1, threat, rankValue(threat, board.metric)));
    lines.push(`TOTAL ${board.rows.length}`);
  } else if (command === "REPORT") {
    if (tokens.length !== 1) fail("arg");
    lines = [renderReport(engine.registry, engine.journal)];
  } else {
    fail("syntax");
  }
  for (const line of lines) console.log(line);
  return false;
}

function run(text) {
  const engine = createEngine();
  for (const raw of text.split(/\r?\n/)) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) continue;
    try {
      if (dispatch(engine, tokens)) break;
    } catch (error) {
      const code = String(error.code || error.message || "syntax").toUpperCase();
      console.log(`ERR ${code}`);
    }
  }
  return 0;
}

function main() {
  return run(fs.readFileSync(0, "utf8"));
}

if (require.main === module) process.exitCode = main();
module.exports = { dispatch, run, main };
