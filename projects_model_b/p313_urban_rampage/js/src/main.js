"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const registryModule = require("./registry");
const journalModule = require("./journal");
const ops = require("./ops");
const search = require("./search");
const metrics = require("./metrics");

function buildEngine() {
  return ops.createOperationEngine(registryModule.createRegistry(), journalModule.createJournal());
}

function resolveLeaderboard(engine, args) {
  if (!engine.registry.ready()) {
    return ["ERR STATE"];
  }
  const stray = lexer.rejectUnknown(args, ["k", "min_score", "max_heat"]);
  if (stray !== undefined) {
    return ["ERR SYNTAX " + stray];
  }
  const k = lexer.requireInt(args, "k", 1, 32);
  if (!k.ok) {
    return [k.code];
  }
  let minScore = 0;
  if (Object.prototype.hasOwnProperty.call(args, "min_score")) {
    const bound = lexer.requireInt(args, "min_score", 0, 999999);
    if (!bound.ok) {
      return [bound.code];
    }
    minScore = bound.value;
  }
  let maxHeat = 99;
  if (Object.prototype.hasOwnProperty.call(args, "max_heat")) {
    const bound = lexer.requireInt(args, "max_heat", 0, 99);
    if (!bound.ok) {
      return [bound.code];
    }
    maxHeat = bound.value;
  }
  return search.renderRanked(engine.registry.all(), k.value, minScore, maxHeat);
}

function resolveReport(engine, args) {
  if (!engine.registry.ready()) {
    return ["ERR STATE"];
  }
  const stray = lexer.rejectUnknown(args, ["id"]);
  if (stray !== undefined) {
    return ["ERR SYNTAX " + stray];
  }
  if (!Object.prototype.hasOwnProperty.call(args, "id")) {
    return metrics.renderRollup(engine.registry);
  }
  const ident = lexer.requireId(args);
  if (!ident.ok) {
    return [ident.code];
  }
  const vig = engine.registry.get(ident.value);
  if (vig === undefined) {
    return ["ERR NOTFOUND " + ident.value];
  }
  return metrics.renderIndividual(vig);
}

function dispatch(engine, parsed) {
  const command = parsed.command;
  if (command === "EXIT" || command === "QUIT") {
    const camp = engine.registry.campaign;
    const turn = camp === null ? 0 : camp.turn;
    return { lines: ["BYE vigilantes=" + engine.registry.count() + " turn=" + turn], stop: true };
  }
  if (command === "INIT") {
    return { lines: engine.handleInit(parsed.args), stop: false };
  }
  if (command === "RECRUIT") {
    return { lines: engine.handleRecruit(parsed.args), stop: false };
  }
  if (command === "DEPLOY") {
    return { lines: engine.handleDeploy(parsed.args), stop: false };
  }
  if (command === "UPGRADE") {
    return { lines: engine.handleUpgrade(parsed.args), stop: false };
  }
  if (command === "ROLLBACK") {
    return { lines: engine.handleRollback(parsed.args), stop: false };
  }
  if (command === "LEADERBOARD") {
    return { lines: resolveLeaderboard(engine, parsed.args), stop: false };
  }
  if (command === "REPORT") {
    return { lines: resolveReport(engine, parsed.args), stop: false };
  }
  return { lines: ["ERR UNKNOWN " + command], stop: false };
}

function runStream(source) {
  const engine = buildEngine();
  const lines = source.split(/\r?\n/);
  for (let i = 0; i < lines.length; i += 1) {
    const parsed = lexer.parseLine(lines[i]);
    if (!parsed.ok) {
      if (parsed.code) {
        console.log(parsed.code);
      }
      continue;
    }
    const result = dispatch(engine, parsed);
    for (let j = 0; j < result.lines.length; j += 1) {
      console.log(result.lines[j]);
    }
    if (result.stop) {
      return;
    }
  }
}

function main() {
  const source = fs.readFileSync(0, "utf8");
  runStream(source);
  return 0;
}

if (require.main === module) {
  process.exit(main());
}

module.exports = { buildEngine, resolveLeaderboard, resolveReport, dispatch, runStream, main };
