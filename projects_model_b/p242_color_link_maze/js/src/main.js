"use strict";

const fs = require("fs");
const { MAX_TOP, commandOf, lexInt, tokenize } = require("./lexer");
const { parseColor } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { filterBlocks, leaderboard, scanLinks } = require("./search");
const { evaluate, renderEval, renderStats, rollup } = require("./metrics");

function handleQuery(tokens, registry, journal) {
  if (tokens.length < 2) return ["ERR ARG_COUNT"];
  const kind = tokens[1].toUpperCase();
  if (kind === "BLOCKS") {
    let color;
    if (tokens.length === 3 && tokens[2].toLowerCase().startsWith("color=")) {
      color = parseColor(tokens[2].split("=")[1]);
      if (color === undefined) return ["ERR COLOR"];
    } else if (tokens.length !== 2) return ["ERR ARG_COUNT"];
    const rows = filterBlocks(registry, color);
    const lines = ["OK QUERY BLOCKS n=" + rows.length];
    rows.forEach((row) => lines.push("BLOCK id=" + row.id + " color=" + row.color +
      " cell=" + row.row + "," + row.col));
    return lines;
  }
  if (kind === "LINKS") {
    if (tokens.length !== 2) return ["ERR ARG_COUNT"];
    const rows = scanLinks(registry);
    const lines = ["OK QUERY LINKS n=" + rows.length];
    rows.forEach((row) => lines.push("LINK a=" + row.a + " b=" + row.b + " color=" + row.color));
    return lines;
  }
  if (kind === "TOP") {
    if (tokens.length !== 3) return ["ERR ARG_COUNT"];
    const limit = lexInt(tokens[2], 1, MAX_TOP);
    if (limit === undefined) return ["ERR RANGE"];
    const rows = leaderboard(registry, limit);
    const lines = ["OK QUERY TOP n=" + rows.length];
    rows.forEach((row, index) => lines.push("RANK rank=" + (index + 1) + " color=" +
      row.color + " links=" + row.links + " score=" + row.score));
    return lines;
  }
  if (kind === "STATS") {
    if (tokens.length !== 2) return ["ERR ARG_COUNT"];
    return renderStats(rollup(registry));
  }
  if (kind === "HISTORY") {
    if (tokens.length !== 2) return ["ERR ARG_COUNT"];
    const actions = journal.history();
    const lines = ["OK QUERY HISTORY n=" + actions.length];
    actions.forEach((action, index) => lines.push("HIST seq=" + (index + 1) + " action=" + action));
    return lines;
  }
  return ["ERR QUERY"];
}

function run(text) {
  const registry = createRegistry();
  const journal = createJournal();
  const operations = createOperations(registry, journal);
  const output = [];
  const lines = text.split("\n");
  for (let index = 0; index < lines.length; index += 1) {
    const tokens = tokenize(lines[index]);
    if (tokens.length === 0) continue;
    const command = commandOf(tokens);
    if (command === "EXIT" || command === "QUIT") break;
    if (command === "INIT") {
      output.push(...operations.init(tokens));
      continue;
    }
    if (registry.getWidth() <= 0) {
      output.push("ERR STATE");
      continue;
    }
    if (command === "PLACE") output.push(...operations.place(tokens));
    else if (command === "LINK") output.push(...operations.link(tokens));
    else if (command === "UNDO") output.push(...(tokens.length === 1 ? operations.undo() : ["ERR ARG_COUNT"]));
    else if (command === "EVAL") output.push(...(tokens.length === 1 ? renderEval(evaluate(registry)) : ["ERR ARG_COUNT"]));
    else if (command === "QUERY") output.push(...handleQuery(tokens, registry, journal));
    else output.push("ERR UNKNOWN_CMD");
  }
  return output;
}

function main() {
  const lines = run(fs.readFileSync(0, "utf8"));
  if (lines.length > 0) process.stdout.write(lines.join("\n") + "\n");
  process.exit(0);
}

main();
