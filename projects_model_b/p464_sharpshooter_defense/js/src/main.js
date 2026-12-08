"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const metrics = require("./metrics");
const search = require("./search");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { createRegistry } = require("./registry");

const SNIPER_SORTS = new Set(["id", "score", "kills", "ammo"]);
const ENEMY_SORTS = new Set(["id", "hp", "progress", "lane"]);

function reportCommand(tokens, registry) {
  if (!registry.inited) {
    return ["ERR NOT_INIT"];
  }
  if (tokens.length < 2) {
    return ["ERR SYNTAX"];
  }
  const mode = tokens[1];
  if (mode === "SUMMARY") {
    if (tokens.length !== 2) {
      return ["ERR SYNTAX"];
    }
    return [metrics.formatSummary(metrics.buildSummary(registry))];
  }
  if (mode === "RANK") {
    if (tokens.length !== 3) {
      return ["ERR SYNTAX"];
    }
    const topResult = lexer.parseInteger(tokens[2], 1, 50);
    if (!topResult.ok) {
      return ["ERR BAD_ARG"];
    }
    const rows = search.rankSnipers(registry, topResult.value);
    return [`REPORT RANK count=${rows.length} ${metrics.formatRank(rows)}`];
  }
  if (mode !== "FILTER") {
    return ["ERR UNKNOWN_CMD"];
  }
  if (tokens.length !== 7) {
    return ["ERR SYNTAX"];
  }
  const role = tokens[2];
  if (role !== "SNIPER" && role !== "ENEMY") {
    return ["ERR BAD_ROLE"];
  }
  const laneResult = lexer.parseInteger(tokens[3], 0, 5);
  const minimumResult = lexer.parseInteger(tokens[4], 0, 100000);
  if (!laneResult.ok || !minimumResult.ok) {
    return ["ERR BAD_ARG"];
  }
  const sortKey = tokens[5];
  const allowed = role === "SNIPER" ? SNIPER_SORTS : ENEMY_SORTS;
  if (!allowed.has(sortKey)) {
    return ["ERR BAD_SORT"];
  }
  const limitResult = lexer.parseInteger(tokens[6], 1, 50);
  if (!limitResult.ok) {
    return ["ERR BAD_ARG"];
  }
  let rows = [];
  let rendered = "";
  if (role === "SNIPER") {
    rows = search.filterSnipers(registry, laneResult.value,
      minimumResult.value, sortKey, limitResult.value);
    rendered = metrics.formatSniperRows(rows);
  } else {
    rows = search.filterEnemies(registry, laneResult.value,
      minimumResult.value, sortKey, limitResult.value);
    rendered = metrics.formatEnemyRows(rows);
  }
  return [`REPORT FILTER role=${role} count=${rows.length} ${rendered}`];
}

function handleLine(line, engine, registry) {
  const tokens = lexer.splitTokens(line);
  if (tokens.length === 0) {
    return { lines: [], stop: false };
  }
  const command = tokens[0];
  if (command === "EXIT" || command === "QUIT") {
    return { lines: [], stop: true };
  }
  if (command === "INIT") {
    return { lines: [engine.initialize(tokens)], stop: false };
  }
  if (command === "REGISTER") {
    return { lines: [engine.register(tokens)], stop: false };
  }
  if (command === "SPAWN") {
    return { lines: [engine.spawn(tokens)], stop: false };
  }
  if (command === "ENGAGE") {
    return { lines: [engine.engage(tokens)], stop: false };
  }
  if (command === "STEP") {
    return { lines: [engine.step(tokens)], stop: false };
  }
  if (command === "ROLLBACK") {
    return { lines: [engine.rollback(tokens)], stop: false };
  }
  if (command === "REPORT") {
    return { lines: reportCommand(tokens, registry), stop: false };
  }
  return { lines: ["ERR UNKNOWN_CMD"], stop: false };
}

function run() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const source = fs.readFileSync(0, "utf8");
  const lines = source.split(/\r?\n/);
  let index = 0;
  while (index < lines.length) {
    const result = handleLine(lines[index], engine, registry);
    for (const line of result.lines) {
      process.stdout.write(line + "\n");
    }
    if (result.stop) {
      break;
    }
    index += 1;
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = run();
}

module.exports = { handleLine, reportCommand, run };
