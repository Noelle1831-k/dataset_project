"use strict";

const fs = require("fs");
const metrics = require("./metrics");
const search = require("./search");
const { createJournal } = require("./journal");
const { lex, parseIntTok } = require("./lexer");
const { createOperations } = require("./ops");
const { createRegistry } = require("./registry");

function dispatch(engine, repo, tokens) {
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "REGISTER") return [engine.register(args)];
  if (command === "SCAN") return [engine.scan(args)];
  if (command === "QUARANTINE") return [engine.quarantine(args)];
  if (command === "ROLLBACK") return [engine.rollback(args)];
  if (command === "FILTER") {
    const result = search.filterItems(repo.all(), args);
    if (result.error !== null) return [result.error];
    const lines = result.rows.map(metrics.renderRow);
    lines.push(`COUNT ${result.rows.length}`);
    return lines;
  }
  if (command === "LEADERBOARD") {
    if (args.length !== 1) return ["ERR ARG"];
    const count = parseIntTok(args[0], 1, 20);
    if (count === null) return ["ERR ARG"];
    const ranked = search.topK(repo.all(), count);
    const lines = ranked.map((item, index) =>
      metrics.renderRank(index + 1, item));
    lines.push(`SHOWN ${ranked.length}`);
    return lines;
  }
  if (command === "REPORT") {
    if (args.length !== 0) return ["ERR ARG"];
    return metrics.renderReport(metrics.evaluateMetrics(repo.all()));
  }
  return ["ERR SYNTAX"];
}

function run(text) {
  const repo = createRegistry();
  const journal = createJournal();
  const engine = createOperations(repo, journal);
  const output = [];
  for (const rawLine of text.split(/\r?\n/)) {
    const tokens = lex(rawLine);
    if (tokens.length === 0) continue;
    const command = tokens[0].toUpperCase();
    if (command === "EXIT" || command === "QUIT") break;
    output.push(...dispatch(engine, repo, tokens));
  }
  return output.length === 0 ? "" : `${output.join("\n")}\n`;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  process.stdout.write(run(input));
  return 0;
}

if (require.main === module) main();
module.exports = { run, dispatch, main };
